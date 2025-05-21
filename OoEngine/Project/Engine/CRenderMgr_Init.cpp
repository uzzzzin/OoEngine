#include "pch.h"
#include "CRenderMgr.h"

#include "CTransform.h"
#include "CMeshRender.h"

#include "CStructuredBuffer.h"

void CRenderMgr::init()
{
	m_Light2DBuffer = new CStructuredBuffer;
	m_Light2DBuffer->SetName(L"m_Light2DBuffer");
	m_Light2DBuffer->Create(sizeof(tLightInfo), 1, SB_TYPE::READ_ONLY, true, nullptr);
	//m_Light2DBuffer->UpdateData(14);

	m_debugGO = new CGameObject;
	m_debugGO->AddComponent(new CTransform);
	m_debugGO->AddComponent(new CMeshRender);
}