#include "pch.h"
#include "FSMUI.h"

#include "ListUI.h"

#include <States/CStateMgr.h>

FSMUI::FSMUI()
	: AssetUI("FSMUI", "##FSMUI", ASSET_TYPE::FSM)
	, startOffset(120)
	, windowFullSizeX(0)
{
}

FSMUI::~FSMUI()
{
}

void FSMUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	Ptr<CFSM> pFSM = dynamic_cast<CFSM*>(GetTarget().Get());
	assert(pFSM.Get());

	//! Name
	ImGui::Text("FSM Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	string strKey = ToString(pFSM->GetKey());
	ImGui::InputText("##FSMUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	const map<wstring, CState*>& states = pFSM->GetStates();

	wstring strPath = CPathMgr::GetContentPath();
	strPath += pFSM->GetRelativePath();

	ImGui::SeparatorText("State List");

	//! State List
	vector<string> vStates;
	for (const auto& iter : states)
	{
		vStates.push_back(ToString(iter.first).c_str());
	}

	static int curIdx = 0;
	if (ImGui::BeginListBox("##StateList", ImVec2(windowFullSizeX-8, 200)))
	{
		for (int i = 0; i < vStates.size(); ++i)
		{
			bool bSelected = (curIdx == i);
			if (ImGui::Selectable(vStates[i].c_str(), bSelected))
			{
				curIdx = i;
				m_ClickedKey = vStates[i];
			}

			if (bSelected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndListBox();
	}

	//! Button - State Delete
	ImGui::SetNextItemWidth(250);
	ImGui::InputTextWithHint("##ClickedState",u8"삭제할 State를 클릭 후, 버튼을 눌러야 삭제됨.", (char*)m_ClickedKey.c_str(), m_ClickedKey.capacity(), ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();
	if (ImGui::Button(u8"STATE 삭제", ImVec2(windowFullSizeX - 250 -16, ImGui::GetFrameHeight())))
	{
		if("" != m_ClickedKey)
			ImGui::OpenPopup(u8"STATE 삭제");
	}
	// MessageBox
	if (ImGui::BeginPopupModal(u8"STATE 삭제", NULL,ImGuiWindowFlags_AlwaysAutoResize))
	{
		string strDel = "<";
		strDel += m_ClickedKey + u8"> State를 정말 삭제하시겠습니까?";
		ImGui::Text(strDel.c_str());
		ImGui::Separator();

		if (ImGui::Button("Yes", ImVec2(60, 25)))
		{
			// 삭제 처리
			pFSM->DeleteState(ToWString(m_ClickedKey));
			m_ClickedKey = "";
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("No", ImVec2(60, 25)))
			ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}

	//! Button - State Add
	static char key[256] = "";
	ImGui::SetNextItemWidth(250);
	ImGui::InputTextWithHint("##StateKey", u8"State Key 입력 후 버튼을 눌러야 생성됨.(Ex.Idle)", key, IM_ARRAYSIZE(key));
	ImGui::SameLine();
	if (ImGui::Button(u8"STATE 추가", ImVec2(windowFullSizeX - 250 - 16, ImGui::GetFrameHeight())))
	{
		m_AddStateKey = key;

		// State들을 보여줍니다.
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if (true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);
				pListUI->SetModalSize(ImVec2(300, 500));

				vector<wstring> vecStateNames;
				CStateMgr::GetStateInfo(vecStateNames);
				
				for (int i = 0; i < vecStateNames.size(); ++i)
				{
					pListUI->AddItem(ToString(vecStateNames[i]));
				}
				pListUI->RegisterDBClickDelegate(this, (UI_DELEGATE_PARAM1)&FSMUI::OnSelectedState);
			}
			else
			{
				pListUI->SetActive(false);
			}
		}
		key[0] = '\0';
	}
	//! Button - Save
	if (ImGui::Button(u8"FSM 저장", ImVec2(windowFullSizeX - 8, 40)))
	{
		pFSM->Save(strPath);
		ImGui::OpenPopup(u8"FSM 저장");
	}
	// MessageBox
	if (ImGui::BeginPopupModal(u8"FSM 저장"))
	{
		ImGui::Text(u8"변경사항이 저장되었습니다.");
		ImGui::Separator();

		if (ImGui::Button(u8"확인", ImVec2(ImGui::GetItemRectSize().x, 25)))
			ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}
	ImGui::SameLine();
}

UINT FSMUI::OnSelectedState(DWORD_PTR _Selected)
{
	Ptr<CFSM> pFSM = dynamic_cast<CFSM*>(GetTarget().Get());
	assert(pFSM.Get());

	if("" != m_AddStateKey)
	{
		string* pStr = (string*)_Selected;
		wstring strName = ToWString(*pStr);
		CState* pSelectedState = CStateMgr::GetState(strName);
		pFSM->AddState(ToWString(m_AddStateKey), pSelectedState);
	}

	return 0;
}