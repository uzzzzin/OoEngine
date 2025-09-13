#include "pch.h"
#include "StateMachineUI.h"
#include "ListUI.h"
#include <Engine/CStateMachine.h>

StateMachineUI::StateMachineUI()
	: ComponentUI("StateMachine", "##StateMachineUI", COMPONENT_TYPE::STATEMACHINE)
	, startOffset(120)
	, nextItemWidth(200)
{
}

StateMachineUI::~StateMachineUI()
{
}

void StateMachineUI::render_tick()
{
	CStateMachine* pStateMachine = GetTarget()->StateMachine();

	ImGui::Text("FSM");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);

	//! Cur FSM Key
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

	//! Cur FSM -> Cur State
	ImGui::Text(u8"현재 State");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);

	string strCurStateKey;
	if (nullptr != pStateMachine->GetDynamicFSM())
	{
		if (L"" != pStateMachine->GetDynamicFSM()->GetCurStateKey())
			strCurStateKey = ToString(pStateMachine->GetDynamicFSM()->GetCurStateKey());
	}
	ImGui::InputText("##CurStateName", (char*)strCurStateKey.c_str(), strCurStateKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! Cur FSM -> States List
	//! State List
	if(nullptr != pStateMachine->GetFSM())
	{
		const map<wstring, CState*>& states = pStateMachine->GetFSM()->GetStates();
		vector<string> vStates;
		for (const auto& iter : states)
		{
			vStates.push_back(ToString(iter.first).c_str());
		}

		if (ImGui::BeginListBox("##StateList", ImVec2(313, 200)))
		{
			for (int i = 0; i < vStates.size(); ++i)
			{
				ImGui::Selectable(vStates[i].c_str());
			}
			ImGui::EndListBox();
		}
	}
}