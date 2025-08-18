#include "pch.h"
#include "TransformUI.h"

TransformUI::TransformUI()
	: ComponentUI("Transform", "##TransformUI", COMPONENT_TYPE::TRANSFORM)
{
	SetSize(ImVec2(0, 200));
}

TransformUI::~TransformUI()
{
}

void TransformUI::render_tick()
{
	// Component 타이틀 출력
	DrawComponentTitle();
}