#include "pch.h"
#include "CameraUI.h"

CameraUI::CameraUI()
	: ComponentUI("Camera", "##CameraUI", COMPONENT_TYPE::CAMERA)
{
	SetSize(ImVec2(0, 200));
}

CameraUI::~CameraUI()
{
}

void CameraUI::render_tick()
{
	// Component 타이틀 출력
	DrawComponentTitle();
}