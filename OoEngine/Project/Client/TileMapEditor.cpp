#include "pch.h"
#include "TileMapEditor.h"

#include "CImGuiMgr.h"

#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

TileMapEditor::TileMapEditor()
	: EditorUI("TileMapEditor", "##TileMapEditor")
{
	m_TileView = CImGuiMgr::GetInst()->FindEditorUI<TileView>("TileView");
	m_AtlasView = CImGuiMgr::GetInst()->FindEditorUI<AtlasView>("AtlasView");
	m_TileMapDetail = CImGuiMgr::GetInst()->FindEditorUI<TileMapDetail>("TileMapDetail");
}

TileMapEditor::~TileMapEditor()
{
}

void TileMapEditor::render_tick()
{
	bool IsTileViewAcitve = m_TileView->IsActive();
	bool IsAtlasViewAcitve = m_AtlasView->IsActive();
	bool IsTileMapDetialAcitve = m_TileMapDetail->IsActive();

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("View##TileMapEditor"))
		{
			if (ImGui::MenuItem("TileMap##TileMapEditor", nullptr, &IsTileViewAcitve))
			{
				m_TileView->SetActive(IsTileViewAcitve);
			}

			if (ImGui::MenuItem("AtlasView##TileMapEditor", nullptr, &IsAtlasViewAcitve))
			{
				m_AtlasView->SetActive(IsAtlasViewAcitve);
			}

			if (ImGui::MenuItem("TileDetail##TileMapEditor", nullptr, &IsTileMapDetialAcitve))
			{
				m_TileMapDetail->SetActive(IsTileMapDetialAcitve);
			}
			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("File##TileMapEditor"))
		{
			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}
}

void TileMapEditor::Activate()
{
	// 이전에 켜져있던 창만, 활성화
	if (true == m_PrevActiveTileView)
		m_TileView->SetActive(true);

	if (true == m_PrevActiveAtlasView)
		m_AtlasView->SetActive(true);

	if (true == m_PrevActiveTileMapDetail)
		m_TileMapDetail->SetActive(true);
}

void TileMapEditor::DeActivate()
{
	// Editor 창이 비활성화 될 때
	// 켜져있던 창들을 기록해둠.
	m_PrevActiveTileView = m_TileView->IsActive();
	m_PrevActiveAtlasView = m_AtlasView->IsActive();
	m_PrevActiveTileMapDetail = m_TileMapDetail->IsActive();

	// Editor 창이 꺼졌으니, 자식 창들도 모두 비활성화
	m_TileView->SetActive(false);
	m_AtlasView->SetActive(false);
	m_TileMapDetail->SetActive(false);
}
