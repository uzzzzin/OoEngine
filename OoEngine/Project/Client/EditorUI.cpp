#include "pch.h"
#include "EditorUI.h"

#include "ComponentUI.h"
#include "AssetUI.h"
#include "ScriptUI.h"

EditorUI::EditorUI(const string& _Title, const string& _ID)
	: m_Title(_Title)
	, m_ID(_ID)
	, m_ParentUI(nullptr)
	, m_Active(true)
	, m_ShowSeparator(false)
	, m_Modal(false)
	, m_Menu(false)
	, m_Move(true)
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

	// 옵션 별 플래그
	UINT Flag = 0;
	if (true == m_Menu)
		Flag |= ImGuiWindowFlags_::ImGuiWindowFlags_MenuBar;
	if (false == m_Move)
		Flag |= ImGuiWindowFlags_::ImGuiWindowFlags_NoMove;


	// 본인이 최상단 부모일 때
	if (true == IsRootUI())
	{
		// Active 확인용
		bool bActive = m_Active;

		if(false == m_Modal)
		{
			// Active 변수와 ImGui 연동
			ImGui::Begin(fullTitle.c_str(), &bActive, Flag);

			SetActive(bActive); // Begin()이 되었을 때 정상작동

			render_tick();

			for (int i = 0; i < m_vecChildUI.size(); ++i)
			{
				m_vecChildUI[i]->tick();
			}

			ImGui::End();
		}
		else // Modal
		{
			ImGui::OpenPopup(fullTitle.c_str());
			ImGui::SetNextWindowSize(m_ModalSize);
			if (ImGui::BeginPopupModal(fullTitle.c_str(), &bActive, Flag))
			{
				SetActive(bActive);

				render_tick();

				for (size_t i = 0; i < m_vecChildUI.size(); ++i)
				{
					m_vecChildUI[i]->tick();
				}

				ImGui::EndPopup();
			}
			else
			{
				SetActive(bActive);
			}
		}
	}
	else // 자식UI인 경우
	{

		if (true == m_ShowSeparator)
		{
			ImGui::Separator(); // 구분선 만들기
		}

		// 만약 this가 ComponentUI로 캐스팅이 된다면 Component 관련 UI이기 때문에 
		// BeginChild로 열 게 아니라 토글로 켜줘야 함.
		// AssetUI, ScriptUI 도!
		if (nullptr != dynamic_cast<const ComponentUI*>(this) || nullptr != dynamic_cast<const AssetUI*>(this) || nullptr != dynamic_cast<const ScriptUI*>(this))
		{
			if(ImGui::CollapsingHeader(fullTitle.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
			//if(ImGui::CollapsingHeader(fullTitle.c_str()))
			{
				render_tick();
			}

			for (int i = 0; i < m_vecChildUI.size(); ++i)
			{
				m_vecChildUI[i]->tick();
			}
		}
		else
		{
			ImGui::BeginChild(fullTitle.c_str(), m_vChildSize);

			render_tick();

			for (int i = 0; i < m_vecChildUI.size(); ++i)
			{
				m_vecChildUI[i]->tick();
			}

			ImGui::EndChild();
		}
	}
}

bool EditorUI::SetActive(bool _Active)
{
	// 변화가 없다면 False 리턴
	if (m_Active == _Active)
		return false;

	m_Active = _Active;

	// False -> True
	if (true == m_Active)
	{
		Activate();
	}
	// True -> False
	else
	{
		DeActivate();
	}

	// 변경이 잘 되었으면 true 리턴
	return true;
}

void EditorUI::SetFocus()
{
	string fullTitle = m_Title + m_ID;
	ImGui::SetWindowFocus(fullTitle.c_str());
}