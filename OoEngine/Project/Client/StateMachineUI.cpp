#include "pch.h"
#include "StateMachineUI.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CStateMachine.h>
#include "ListUI.h"

StateMachineUI::StateMachineUI()
	: ComponentUI("StateMachine", "##StateMachineUI", COMPONENT_TYPE::STATEMACHINE)
	, startOffset(120)
	//, nextItemWidth(0)
	, windowFullSizeX(0)
{
}

StateMachineUI::~StateMachineUI()
{
}

void StateMachineUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4;
	//nextItemWidth = ImGui::GetWindowSize().x - 12 - startOffset; // (4 + 8은 오프셋)
	CStateMachine* pStateMachine = GetTarget()->StateMachine();

	ImGui::Text("FSM");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	//! InputText - Cur FSM Key
	string strCurFSMKey;
	if (nullptr != pStateMachine->GetFSM())
	{
		strCurFSMKey = ToString(pStateMachine->GetFSM()->GetKey());
	}

	ImGui::InputText("##CurFSMName", (char*)strCurFSMKey.c_str(), strCurFSMKey.capacity(), ImGuiInputTextFlags_ReadOnly);
	
	// FSM 세팅 DragDrop 활성화
	if (ImGui::BeginDragDropTarget())
	{
		// ContentUI의 것만 Drop된 걸로 인정한다.
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		// Drop이 되어야 payload가 채워짐.
		if (nullptr != payload)
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::FSM == pAsset->GetType()) // FSM만 세팅으로 들어올 수 있음.
			{
				pStateMachine->SetFSM((CFSM*)pAsset.Get());
			}
		}
		ImGui::EndDragDropTarget();
	}

	//! InputText - Cur FSM -> Cur State
	ImGui::Text(u8"현재 State");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	string strCurStateKey;
	if (nullptr != pStateMachine->GetDynamicFSM())
	{
		if (L"" != pStateMachine->GetDynamicFSM()->GetCurStateKey())
			strCurStateKey = ToString(pStateMachine->GetDynamicFSM()->GetCurStateKey());
	}
	ImGui::InputText("##CurStateName", (char*)strCurStateKey.c_str(), strCurStateKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! ListBox - State List
	ImGui::SeparatorText(u8"보유한 State 목록");
	if(nullptr != pStateMachine->GetFSM())
	{
		const map<wstring, CState*>& states = pStateMachine->GetFSM()->GetStates();
		vector<string> vStates;
		for (const auto& iter : states)
		{
			vStates.push_back(ToString(iter.first).c_str());
		}

		if (ImGui::BeginListBox("##StateList", ImVec2(windowFullSizeX -16, 100)))
		{
			for (int i = 0; i < vStates.size(); ++i)
			{
				ImGui::Selectable(vStates[i].c_str());
			}
			ImGui::EndListBox();
		}
	}

	//! ListBox - State Change Log
	ImGui::SeparatorText(u8"State LogSystem");
	if (nullptr != pStateMachine->GetFSM())
	{
		if(curStateKey != strCurStateKey) // 현재 받아온 StateKey와 저장해둔 Key가 다르면 ChangeState 된 상태라는 거 
		{
			stateLogs.push_back(strCurStateKey);
			curStateKey = strCurStateKey;
		}

		if (ImGui::BeginListBox("##StateLog", ImVec2(windowFullSizeX - 16, 200)))
		{
			for (int i = 0; i < stateLogs.size(); ++i)
			{
				ImGui::PushID(i);
				ImGui::Selectable(stateLogs[i].c_str());
				ImGui::Separator();
				ImGui::PopID();
			}

			ImGui::SetScrollHereY(1.0f); // 스크롤을 무조건 아래로 내려서 최신 state를 보이게 함.
			ImGui::EndListBox();
		}
	}

	// 게임 플레이 중일 때만 StateLog를 기록
	if (LEVEL_STATE::STOP == CUR_LEVEL->GetState())
	{
		if(0 != stateLogs.size())
			stateLogs.clear();
	}
}