#include "pch.h"
#include "Animator2DUI.h"

Animator2DUI::Animator2DUI()
	: ComponentUI("Animator2D", "##Animator2DUI", COMPONENT_TYPE::ANIMATOR2D)
	, startOffset(100)
	, windowFullSizeX(0)
{
}

Animator2DUI::~Animator2DUI()
{
}

void Animator2DUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
	//TODO Animator2D UI 채워넣으세요
}