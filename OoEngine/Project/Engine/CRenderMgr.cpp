#include "pch.h"
#include "CRenderMgr.h"

#include "CTimeMgr.h"
#include "CDevice.h"

#include "CCamera.h"
#include "CTransform.h"

#include "CAssetMgr.h"
#include "CMeshRender.h"

CRenderMgr::CRenderMgr()
	: m_debugGO(nullptr)
{

}

CRenderMgr::~CRenderMgr()
{
	if (m_debugGO != nullptr)
		delete m_debugGO;
}

void CRenderMgr::RegisterCamera(CCamera* _Cam, int _Idx)
{
	if (m_vecCam.size() <= _Idx + 1)
	{
		m_vecCam.resize(_Idx + 1);
	}

	// 동일한 우선순위의 카메라가 이미 존재하면 assert
	assert(nullptr == m_vecCam[_Idx]);

	m_vecCam[_Idx] = _Cam;
}

void CRenderMgr::tick()
{
	float ClearColor[4] = { 0.3f, 0.3f, 0.3f, 1.f };
	CDevice::GetInst()->ClearRenderTarget(ClearColor);

	render();
	render_debug();

	CDevice::GetInst()->Present();
}

void CRenderMgr::render()
{
	for (size_t i = 0; i < m_vecCam.size(); ++i)
	{
		m_vecCam[i]->render();
	}
}

void CRenderMgr::render_debug()
{
	g_Transform.matView = m_vecCam[0]->GetViewMat(); // 0번째 Cam 임시
	g_Transform.matProj = m_vecCam[0]->GetProjMat();

	list<tDebugShapeInfo>::iterator iter = m_DbgShapeInfo.begin();
	for (; iter != m_DbgShapeInfo.end();)
	{
		switch ((*iter).eShape)
		{
		case DEBUG_SHAPE::RECT:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh_Debug"));
			break;
		case DEBUG_SHAPE::CIRCLE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"CircleMesh_Debug"));
			break;
		case DEBUG_SHAPE::CUBE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"CubeMesh"));
			break;
		case DEBUG_SHAPE::SPHERE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"SphereMesh"));
			break;
		default:
			break;
		}

		m_debugGO->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"DebugMtrl"));
		m_debugGO->MeshRender()->GetMaterial()->SetScalarParam(VEC4_0, (*iter).vColor);
		m_debugGO->Transform()->SetWorldMat((*iter).matWorld);
		m_debugGO->Transform()->UpdateData();

		m_debugGO->render();

		(*iter).fDuration += DT;
		if ((*iter).fLifeTime <= (*iter).fDuration)
		{
			iter = m_DbgShapeInfo.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}
