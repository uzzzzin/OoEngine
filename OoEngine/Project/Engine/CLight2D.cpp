#include "pch.h"
#include "CLight2D.h"
#include "CRenderMgr.h"

CLight2D::CLight2D()
	: CComponent(COMPONENT_TYPE::LIGHT2D)
{
}

CLight2D::~CLight2D()
{
}


void CLight2D::finaltick()
{
	// 매 틱마다 RenderMgr에서 관리되는 광원은 Clear됨.
	// 
	// 이번 틱에 실제로 광원 역할을 할 광원은 RenderMgr를 통해 관리되고 -->Register 하니까
	// 구조화 버퍼를 통해 GPU로 광원 값들을 전달해 광원 렌더링 함.
	CRenderMgr::GetInst()->RegisterLight2D(this);
}