#include "pch.h"
#include "TileView.h"

TileView::TileView()
	: TileMapEditorPanel("TileView","##TileMapEditorTileView")
{
}

TileView::~TileView()
{
}

void TileView::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();
}