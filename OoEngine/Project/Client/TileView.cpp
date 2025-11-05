#include "pch.h"
#include "TileView.h"

#include <Engine/CTileMap.h>
#include "AtlasView.h"
#include "TileMapDetail.h"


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

	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

}

void TileView::DeActivate()
{
	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

	if (nullptr != pTileMap)
	{
		pTileMap->SetTileMapCapture(false);
	}
}
