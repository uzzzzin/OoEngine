#include "pch.h"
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
}