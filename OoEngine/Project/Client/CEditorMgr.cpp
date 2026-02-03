#include "pch.h"
#include "CEditorMgr.h"

#include "CGameObjectEx.h"
#include <Engine/CRenderMgr.h>
#include <Engine/components.h>
#include "CEditorCameraScript.h"

CEditorMgr::CEditorMgr()
{

}

CEditorMgr::~CEditorMgr()
{
	Delete_Vec(m_vecEditorGO);
}

void CEditorMgr::init()
{
	CGameObject* pEditorCam = new CGameObjectEx;
	pEditorCam->AddComponent(new CTransform);
	pEditorCam->AddComponent(new CCamera);
	pEditorCam->AddComponent(new CEditorCameraScript);
	pEditorCam->Transform()->SetRelativePos(Vec3(0.f, 0.f, -500.f));
	pEditorCam->Camera()->LayerRenderAllActive();
	pEditorCam->Camera()->SetProjType(PROJ_TYPE::ORTHOGRAPHIC);

	// m_vecEditorGO 의 0번째 자리는 EditorCamera로 간주합니다.
	CRenderMgr::GetInst()->RegisterEditorCamera(pEditorCam->Camera());
	m_vecEditorGO.push_back(pEditorCam);
}

void CEditorMgr::tick()
{
	for (int i = 0; i < m_vecEditorGO.size(); ++i)
	{
		m_vecEditorGO[i]->tick();
	}

	for (int i = 0; i < m_vecEditorGO.size(); ++i)
	{
		m_vecEditorGO[i]->finaltick();
	}
}

void CEditorMgr::RenderLayer(int _LayerIdx)
{
	// 렌더할 레이어의 인덱스
	int layerIdx = _LayerIdx;


	// -2 : 모두 켜기
	// -1 : 모두 끄기
	// 0-31 : 해당 레이어 ON/OFF

	CCamera* pCam = m_vecEditorGO[0]->Camera();

	switch (layerIdx)
	{
	case -2:
		pCam->LayerRenderAllActive(); break;

	case -1:
		pCam->LayerRenderAllDeactive(); break;

	case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
	case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19:
	case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
	case 30: case 31:
		pCam->LayerRenderActiveToggle(layerIdx); break;

	default:
		assert(nullptr);
		break;
	}

}