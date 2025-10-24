#include "pch.h"
#include "AtlasView.h"

#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

AtlasView::AtlasView()
	: TileMapEditorPanel("AtlasView", "##TileMapEditorAtlasView")
{
}

AtlasView::~AtlasView()
{
}

void AtlasView::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();
}
