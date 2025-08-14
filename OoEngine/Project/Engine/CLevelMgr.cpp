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

	m_CurLevel->tick();
	m_CurLevel->finaltick();
}