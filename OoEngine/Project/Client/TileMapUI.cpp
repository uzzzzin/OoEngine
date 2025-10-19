#include "pch.h"
#include "TileMapUI.h"


TileMapUI::TileMapUI()
	: ComponentUI("TileMap", "##TileMapUI", COMPONENT_TYPE::TILEMAP)
	, startOffset(100)
	, windowFullSizeX(0)
{
}

TileMapUI::~TileMapUI()
{
}

void TileMapUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
	//TODO Tilemap UI 채워넣으세요

	if (ImGui::Button(u8"TileMap Editor Open"))
	{
		int a = 0;
	}
}