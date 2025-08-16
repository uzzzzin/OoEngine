#include "pch.h"
#include "CLevelMgr.h"

//#include "CAssetMgr.h"
//#include "CDevice.h"
#include "CLevel.h"
#include "CLayer.h"
//
//#include "CCollisionMgr.h"
//
//#include "CGameObject.h"
//#include "components.h"
//
//#include "CPlayerScript.h"
//#include "CCameraMoveScript.h"
//#include "CMissileScript.h"
//
//#include "CMesh.h"
//#include "CGraphicsShader.h"
//#include "CTexture.h"
//#include "CPrefab.h"
//
//#include "CSetColorShader.h"
//#include "CStructuredBuffer.h"

CLevelMgr::CLevelMgr()
	: m_CurLevel(nullptr)
{

}

CLevelMgr::~CLevelMgr()
{
	if (nullptr != m_CurLevel)
		delete m_CurLevel;
}

void CLevelMgr::init()
{
}

void CLevelMgr::tick()
{
	if (nullptr == m_CurLevel)
		return;

	// 이전 프레임에 등록된 레이어 별 GO들 clear..
	m_CurLevel->clear();

	// PLAY 상태일 때만 tick
	if (LEVEL_STATE::PLAY == m_CurLevel->GetState())
	{
		m_CurLevel->tick();
	}

	// finaltick은 계속 돌도록
	m_CurLevel->finaltick();
}

void CLevelMgr::ChangeLevel(CLevel* _NextLevel)
{
	if (nullptr != m_CurLevel)
	{
		delete m_CurLevel;
		m_CurLevel = nullptr;
	}

	m_CurLevel = _NextLevel;
}