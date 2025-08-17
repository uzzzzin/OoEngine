#include "pch.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

#include "TransformUI.h"

Inspector::Inspector()
	:EditorUI("Inspector","##Inspector")
	, m_SelectedGO(nullptr)
{
	m_TransformUI = new TransformUI;
	AddChildUI(m_TransformUI);
}

Inspector::~Inspector()
{
}

void Inspector::SetSelectedGO(CGameObject* _GO)
{
	m_SelectedGO = _GO;
}

void Inspector::render_tick()
{
	if (nullptr == m_SelectedGO)
	{
		CLevel* pLevel = CUR_LEVEL;
		if (nullptr != pLevel)
		{
			CGameObject* pGO = pLevel->FindGOByName(L"Player");
			if (nullptr != pGO)
			{
				SetSelectedGO(pGO);
			}
		}
		return;
	}

	ImGui::Text("TEST-Inspector");
}
