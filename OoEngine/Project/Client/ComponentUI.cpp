#include "pch.h"
#include "ComponentUI.h"

ComponentUI::ComponentUI(const string& _Title, const string& _ID, COMPONENT_TYPE _Type)
	: EditorUI(_Title, _ID)
	, m_TargetGO(nullptr)
	, m_Type(_Type)
{
}

ComponentUI::~ComponentUI()
{
}

void ComponentUI::SetTarget(CGameObject* _TargetGO)
{
	m_TargetGO = _TargetGO;

	if (nullptr == m_TargetGO)
	{
		SetActive(false);
	}
	else
	{
		// 타겟GO가 해당 컴포넌트를 안 들고 있다면 UI 비활성화
		if (nullptr == m_TargetGO->GetComponent(m_Type))
		{
			SetActive(false);
		}
		else
		{
			SetActive(true);
		}
	}
}

//void ComponentUI::DrawComponentTitle()
//{
//	//TODO CollapsingHeader로 구조 변경하기
//	//if(ImGui::CollapsingHeader(COMPONENT_TYPE_STRING[(UINT)GetComponentType()], ImGuiTreeNodeFlags_DefaultOpen))
//	//{
//		ImGui::PushID(0);
//		ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(2 / 7.0f, 0.4f, 0.4f));
//		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, (ImVec4)ImColor::HSV(2 / 7.0f, 0.4f, 0.4f));
//		ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImVec4)ImColor::HSV(2 / 7.0f, 0.4f, 0.4f));
//
//		ImGui::Button(COMPONENT_TYPE_STRING[(UINT)GetComponentType()]);
//		ImGui::PopStyleColor(3);
//		ImGui::PopID();
//	//}
//}
