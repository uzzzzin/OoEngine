#include "pch.h"
#include "CRenderMgr.h"

#include "CTransform.h"
#include "CMeshRender.h"

void ::CRenderMgr::init()
{
	m_debugGO = new CGameObject;
	m_debugGO->AddComponent(new CTransform);
	m_debugGO->AddComponent(new CMeshRender);
}