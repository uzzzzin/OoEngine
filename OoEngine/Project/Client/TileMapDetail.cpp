#include "pch.h"
#include "TileMapDetail.h"

#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

TileMapDetail::TileMapDetail()
	: TileMapEditorPanel("TileMapDetail", "##TileMapEditorTileMapDetail")
{
}

TileMapDetail::~TileMapDetail()
{
}

void TileMapDetail::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();

	//! Test - Panel DragDrop 영역 버튼과 겹치는지
	ImGui::Text(u8"Test!! 이것도 겹치게 보여야 해요.");
}