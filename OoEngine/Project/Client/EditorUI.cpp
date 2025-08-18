#include "pch.h"
#include "EditorUI.h"

EditorUI::EditorUI(const string& _Title, const string& _ID)
	: m_Title(_Title)
	, m_ID(_ID)
	, m_ParentUI(nullptr)
	, m_Active(true)
	, m_ShowSeparator(false)
{
}

EditorUI::~EditorUI()
{
	Delete_Vec(m_vecChildUI);
}

void EditorUI::tick()
{
	// 비활성화되면 tick 안 돎.
	if (false == m_Active)
		return;

	string fullTitle = m_Title + m_ID;

	// 본인이 최상단 부모일 때
	if (true == IsRootUI())
	{
		// Active 변수와 ImGui 연동
		ImGui::Begin(fullTitle.c_str(), &m_Active);

		render_tick();

		for (int i = 0; i < m_vecChildUI.size(); ++i)
		{
			m_vecChildUI[i]->tick();
		}

		ImGui::End();
	}
	else // 자식UI인 경우
	{

		if (true == m_ShowSeparator)
		{
			ImGui::Separator(); // 구분선 만들기
		}

		ImGui::BeginChild(fullTitle.c_str(), m_vChildSize);

		render_tick();

		for (int i = 0; i < m_vecChildUI.size(); ++i)
		{
			//if (true == m_vecChildUI[i]->m_ShowSeparator)
			//{
			//	ImGui::Separator(); // 구분선 만들기
			//}

			m_vecChildUI[i]->tick();
		}

		ImGui::EndChild();
	}
}