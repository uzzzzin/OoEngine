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
	pEditorCam->Camera()->LayerRenderAllActive();
	//pEditorCam->Camera()->SetProjType(PROJ_TYPE::PERSPECTIVE);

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