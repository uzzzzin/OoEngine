#include "pch.h"
#include "CMeshRender.h"

#include "CMesh.h"
#include "CGraphicsShader.h"
#include "CMaterial.h"

#include "CRenderMgr.h"

#include "CGameObject.h"
#include "CTransform.h"
#include "CAnimator2D.h"


CMeshRender::CMeshRender()
	: CRenderComponent(COMPONENT_TYPE::MESHRENDER)
{

}

CMeshRender::~CMeshRender()
{
}

void CMeshRender::UpdateData()
{
	Transform()->UpdateData();

	if (nullptr != GetMaterial())
	{
		GetMaterial()->UpdateData();
	}

}

void CMeshRender::finaltick()
{
	if (CRenderMgr::GetInst()->IsDebugOption()) // 디버그 모드 활성화 상태
	{
		GamePlayStatic::DrawDebugCross(Transform()->GetWorldPos(), 20.f, Vec3(1.f, 0.f, 1.f), true);
		//GamePlayStatic::DrawDebugCircle(Transform()->GetWorldPos(), 100, Vec3(1,0,1), true);
	}
}

void CMeshRender::render()
{
	//? 물체 Render가 안 되면 일단 여기부터 확인
	if (nullptr == GetMesh() || nullptr == GetMaterial())
		return;

	if (Animator2D())
	{
		Animator2D()->UpdateData();
	}
	else
	{
		Animator2D()->Clear();
	}

	UpdateData();
	GetMesh()->render();
}

void CMeshRender::SaveToFile(FILE* _File)
{
	CRenderComponent::SaveToFile(_File);
}

void CMeshRender::LoadFromFile(FILE* _File)
{
	CRenderComponent::LoadFromFile(_File);
}
