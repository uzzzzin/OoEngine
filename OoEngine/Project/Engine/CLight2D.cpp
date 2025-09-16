#include "pch.h"
#include "CLight2D.h"
#include "CRenderMgr.h"
#include "CTransform.h"

CLight2D::CLight2D()
	: CComponent(COMPONENT_TYPE::LIGHT2D)
	, m_LightIdx(-1)
{
}

CLight2D::~CLight2D()
{
}


void CLight2D::finaltick()
{
	// 월드 위치, 방향값을 LightInfo에 갱신해놓는다.
	m_Info.vWorldPos = Transform()->GetWorldPos();
	m_Info.vWorldDir = Transform()->GetWorldDir(DIR_TYPE::RIGHT);

	// 매 틱마다 RenderMgr에서 관리되는 광원은 Clear됨.
	// 이번 틱에 실제로 광원 역할을 할 광원은 RenderMgr를 통해 관리되고 -->Register 하니까
	// 구조화 버퍼를 통해 GPU로 광원 값들을 전달해 광원 렌더링 함.
	m_LightIdx = CRenderMgr::GetInst()->RegisterLight2D(this);
}

void CLight2D::SaveToFile(FILE* _File)
{
	fwrite(&m_Info, sizeof(tLightInfo), 1, _File);
}

void CLight2D::LoadFromFile(FILE* _File)
{
	fread(&m_Info, sizeof(tLightInfo), 1, _File);
}
