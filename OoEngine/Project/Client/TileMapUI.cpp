#include "pch.h"
#include "TileMapUI.h"


TileMapUI::TileMapUI()
	: ComponentUI("TileMap", "##TileMapUI", COMPONENT_TYPE::TILEMAP)
{
	SetSize(ImVec2(0, 200));
}

TileMapUI::~TileMapUI()
{
}

void TileMapUI::render_tick()
{
	// Component 타이틀 출력
	DrawComponentTitle();
}