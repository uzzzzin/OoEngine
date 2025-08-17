#include "pch.h"
#include "Inspector.h"

#include <ImGui/imgui.h>
#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

Inspector::Inspector()
	:EditorUI("Inspector","##Inspector")
	, m_SelectedGO(nullptr)
{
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

	Vec3 vPos = m_SelectedGO->Transform()->GetRelativePos();
	Vec3 vScale = m_SelectedGO->Transform()->GetRelativeScale();
	Vec3 vRotation = m_SelectedGO->Transform()->GetRelativeRotation();

	ImGui::InputFloat3("Position", &vPos.x);
	ImGui::InputFloat3("Scale", &vScale.x);
	ImGui::InputFloat3("Rotation", &vRotation.x);
}
