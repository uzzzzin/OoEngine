#include "pch.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

#include "TransformUI.h"
#include "MeshRenderUI.h"
#include "Animator2DUI.h"
#include "CameraUI.h"
#include "Collider2DUI.h"
#include "Light2DUI.h"
#include "TileMapUI.h"
#include "ParticleSystemUI.h"

Inspector::Inspector()
	:EditorUI("Inspector","##Inspector")
	, m_TargetGO(nullptr)
{
	// ComponentUI 생성
	CreateComponentUI();
}

Inspector::~Inspector()
{
}

void Inspector::SetTargetGO(CGameObject* _GO)
{
	m_TargetGO = _GO;

	for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		// 해당 UI가 아직 생성되지 않았을 수도 있음.
		if (nullptr == m_arrComUI[i])
			continue;

		// 컴포넌트 UI에 TargetGO를 세팅해줌.
		m_arrComUI[i]->SetTarget(m_TargetGO);
	}
}

void Inspector::render_tick()
{
	if (nullptr == m_TargetGO)
	{
		CLevel* pLevel = CUR_LEVEL;
		if (nullptr != pLevel)
		{
			CGameObject* pGO = pLevel->FindGOByName(L"MainCamera");
			SetTargetGO(pGO); // 못 찾으면 nullptr 그대로 세팅됨.
		}
		else
		{
			SetTargetGO(nullptr);
		}
		return;
	}

	ImGui::Text(u8"한글은 u8을 앞에 붙이면 돼요");
}

void Inspector::CreateComponentUI()
{
	m_arrComUI[(UINT)COMPONENT_TYPE::TRANSFORM] = new TransformUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::ANIMATOR2D] = new Animator2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::CAMERA] = new CameraUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::COLLIDER2D] = new Collider2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::LIGHT2D] = new Light2DUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::MESHRENDER] = new MeshRenderUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::TILEMAP] = new TileMapUI;
	m_arrComUI[(UINT)COMPONENT_TYPE::PARTICLESYSTEM] = new ParticleSystemUI;

	
	for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		if (nullptr == m_arrComUI[i]) // 미구현된 ComponentUI는 넘어가기
			continue;

		m_arrComUI[i]->SetActive(true);
		m_arrComUI[i]->SetShowSeparator(true);
		AddChildUI(m_arrComUI[i]);

	}
}
