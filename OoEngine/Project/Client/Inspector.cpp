#include "pch.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

#include "TransformUI.h"
#include "MeshRenderUI.h"

Inspector::Inspector()
	:EditorUI("Inspector","##Inspector")
	, m_TargetGO(nullptr)
{
	// TransformUI
	m_arrComUI[(UINT)COMPONENT_TYPE::TRANSFORM] = new TransformUI;
	AddChildUI(m_arrComUI[(UINT)COMPONENT_TYPE::TRANSFORM]);

	// MeshRenderUI
	m_arrComUI[(UINT)COMPONENT_TYPE::MESHRENDER] = new MeshRenderUI;
	AddChildUI(m_arrComUI[(UINT)COMPONENT_TYPE::MESHRENDER]);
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
			CGameObject* pGO = pLevel->FindGOByName(L"Player");
			if (nullptr != pGO)
			{
				SetTargetGO(pGO);
			}
		}
		return;
	}

	ImGui::Text("TEST-Inspector");
}
