#include "pch.h"
#include "CRenderComponent.h"


CRenderComponent::CRenderComponent(COMPONENT_TYPE _Type)
	: CComponent(_Type)
{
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