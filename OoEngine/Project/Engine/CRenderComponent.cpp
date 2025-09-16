#include "pch.h"
#include "CRenderComponent.h"

CRenderComponent::CRenderComponent(COMPONENT_TYPE _Type)
	: CComponent(_Type)
{
}

CRenderComponent::CRenderComponent(const CRenderComponent& _Other)
	: CComponent(_Other)
	, m_Mesh(_Other.m_Mesh)
	, m_CurMtrl(nullptr)
	, m_SharedMtrl(_Other.m_SharedMtrl)
	, m_DynamicMtrl(nullptr)
{
	// 원본 컴포넌트가 동적 재질을 가지고 있고, 현재 원본 컴포넌트가 그 동적재질을 사용중이라면
	if (nullptr != _Other.m_DynamicMtrl && _Other.m_DynamicMtrl == _Other.m_CurMtrl)
	{
		// 1. 복사되는 컴포넌트도 자신만의 동적재질을 가져야하고,
		GetDynamicMaterial();
		// 2. 원본 컴포넌트의 동적 재질 세팅값을 똑같이 그대로 받아와야 한다.
		m_DynamicMtrl = _Other.m_DynamicMtrl;
	}
	// 원본 컴포넌트가 현재 사용중인 재질이 Shared라면
	else if (nullptr != _Other.m_SharedMtrl && _Other.m_SharedMtrl == _Other.m_CurMtrl)
	{
		// 현재 재질을 (지금 사용중인)원본 컴포넌트의 Shared 재질로 복사해온다.
		m_CurMtrl = _Other.m_SharedMtrl;
	}
}

CRenderComponent::~CRenderComponent()
{
}

void CRenderComponent::SetMaterial(Ptr<CMaterial> _Mtrl)
{
	// 동적 재질을 받아와 세팅할 수 없어요.
	assert(!_Mtrl->IsDynamic()); // --> 동적 재질이라면 터짐

	m_CurMtrl = m_SharedMtrl = _Mtrl;

	// 재질이 변경되면 기존에 복사본 받아둔 DynamicMaterial 을 삭제한다.
	m_DynamicMtrl = nullptr;
}

Ptr<CMaterial> CRenderComponent::GetDynamicMaterial()
{
	if (nullptr == m_SharedMtrl) // SharedMtrl이 null이라면 렌더링 자체가 불가
		return nullptr;

	if (nullptr != m_DynamicMtrl) // DynamicMtrl을 이전에 생성한 적이 있다면 그걸 반환
	{ 
		m_CurMtrl = m_DynamicMtrl; // DynamicMtrl이 현재 Mtrl로 설정되어있지 않다면 설정도 해줘요.
		return m_DynamicMtrl;
	}

	// DynamicMtrl이 nullptr이었다면 동적재질을 만들어야 함.
	m_CurMtrl = m_DynamicMtrl = m_SharedMtrl->GetDynamicMtrl();
	return m_DynamicMtrl;
}

void CRenderComponent::RevertToSharedMaterial()
{
	m_CurMtrl = m_SharedMtrl;
	//m_DynamicMtrl = nullptr; 굳이 없어도 될 것 같음 --> 동적 재질 재사용
}

void CRenderComponent::SaveToFile(FILE* _File)
{
	SaveAssetRef(m_Mesh, _File);
	SaveAssetRef(m_SharedMtrl, _File);
}

void CRenderComponent::LoadFromFile(FILE* _File)
{
	LoadAssetRef(m_Mesh, _File);
	LoadAssetRef(m_SharedMtrl, _File);

	SetMaterial(m_SharedMtrl);
}