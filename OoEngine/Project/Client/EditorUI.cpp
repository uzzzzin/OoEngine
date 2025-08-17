#include "pch.h"
#include "EditorUI.h"
#include <ImGui/imgui.h>

EditorUI::EditorUI(const string& _Title, const string& _ID)
	: m_Title(_Title)
	, m_ID(_ID)
{
}

EditorUI::~EditorUI()
{
}

void EditorUI::tick()
{
	// ImGui는 Title에 ##이 붙으면 뒤에는 눈에 보이지 않도록 설정됨.
	string fullTitle = m_Title + m_ID;

	ImGui::Begin(fullTitle.c_str());

	// 자식 클래스에서 구현되는 부분
	render_tick();

	ImGui::End();
}