#include "pch.h"
#include "TileMapEditor.h"

#include "CImGuiMgr.h"

#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

TileMapEditor::TileMapEditor()
	: EditorUI("TileMapEditor", "##TileMapEditor")
	, m_Panel{}
	, m_PrevActive{}
{
	m_Panel[TILEVIEW] = CImGuiMgr::GetInst()->FindEditorUI<TileView>("TileView");
	m_Panel[ATLASVIEW] = CImGuiMgr::GetInst()->FindEditorUI<AtlasView>("AtlasView");
	m_Panel[TILEMAPDETAIL] = CImGuiMgr::GetInst()->FindEditorUI<TileMapDetail>("TileMapDetail");

	for (UINT i = 0; i < 3; ++i)
	{
		m_Panel[i]->SetActive(true);
		m_Panel[i]->SetOwner(this);
	}
}

TileMapEditor::~TileMapEditor()
{
}

void TileMapEditor::render_tick()
{
	bool IsActive[3] = { m_Panel[TILEVIEW]->IsActive(), m_Panel[ATLASVIEW]->IsActive(), m_Panel[TILEMAPDETAIL]->IsActive()};

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("View##TileMapEditor"))
		{
			if (ImGui::MenuItem("TileMap##TileMapEditor", nullptr, &IsActive[TILEVIEW]))
			{
				m_Panel[TILEVIEW]->SetActive(IsActive[TILEVIEW]);
			}

			if (ImGui::MenuItem("AtlasView##TileMapEditor", nullptr, &IsActive[ATLASVIEW]))
			{
				m_Panel[ATLASVIEW]->SetActive(IsActive[ATLASVIEW]);
			}

			if (ImGui::MenuItem("TileDetail##TileMapEditor", nullptr, &IsActive[TILEMAPDETAIL]))
			{
				m_Panel[TILEMAPDETAIL]->SetActive(IsActive[TILEMAPDETAIL]);
			}
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("File##TileMapEditor"))
		{
			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}

	if (nullptr == m_Target || nullptr == m_Target->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;
	
	//! Test용 타겟 이름 확인
	ImGui::Text(ToString(m_Target->GetName()).c_str());

}

void TileMapEditor::Activate()
{
	// 이전에 켜져있던 창만, 활성화
	for (int i = 0; i < 3; ++i)
	{
		if (true == m_PrevActive[i])
			m_Panel[i]->SetActive(true);
	}
}

void TileMapEditor::DeActivate()
{
	for (int i = 0; i < 3; ++i)
	{
		// Editor 창이 비활성화 될 때
		// 켜져있던 창들을 기록해둠.
		m_PrevActive[i] = m_Panel[i]->IsActive();
		// Editor 창이 꺼졌으니, 자식 창들도 모두 비활성화
		m_Panel[i]->SetActive(false);
	}	
}

void TileMapEditor::SetTarget(CGameObject* _Target)
{
	m_Target = _Target;

	// Panel들에게도 세팅해줘야 해요
	for (int i = 0; i < 3; ++i)
	{
		m_Panel[i]->SetTarget(m_Target);
	}
}