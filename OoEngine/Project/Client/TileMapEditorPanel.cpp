#include "pch.h"
#include "TileMapEditorPanel.h"

#include "TileMapEditor.h"

TileMapEditorPanel::TileMapEditorPanel(const string& _Name, const string& _ID)
	: EditorUI(_Name, _ID)
	, m_Owner(nullptr)
{
}

TileMapEditorPanel::~TileMapEditorPanel()
{
}

void TileMapEditorPanel::render_tick()
{
	// Target GO Drag/Drop 받을 수 있도록 함.

	// 보이지 않는 버튼으로 드롭 영역 생성
	ImVec2 drop_size = ImGui::GetContentRegionAvail(); // 창 전체 크기
	ImGui::InvisibleButton("##drop_full", drop_size);
	ImGui::SetNextItemAllowOverlap();  // 다른 요소들에 겹칠 수 있음.

	// 무언가 Drag해서 들어온 항목이 this에 Drop되었을 때
	if (ImGui::BeginDragDropTarget())
	{
		// Outliner의 것만(즉 GO) Drop된 걸로 인정한다.
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Outliner");

		// Drop이 되어야 payload가 채워짐.
		if (nullptr != payload)
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			CGameObject* pGO = (CGameObject*)dwData;
			// TileMap 컴포넌트를 가진 GO만 타겟으로 인정됨.
			if (nullptr != pGO && nullptr != pGO->GetComponent(COMPONENT_TYPE::TILEMAP))
			{
				// 이 함수 안에서 Editor한테 세팅하고, 다른 패널들한테도 세팅해요.
				m_Target = pGO;
				m_Owner->SetTarget(m_Target);
			}
		}
		ImGui::EndDragDropTarget();
	}


	if (nullptr == m_Target || nullptr == m_Target->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	//! Test용 타겟 이름 확인
	ImGui::Text(ToString(m_Target->GetName()).c_str());
}