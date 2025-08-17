#include "pch.h"
#include "TransformUI.h"

TransformUI::TransformUI()
	: EditorUI("Transform", "##Transform")
{
	SetSize(ImVec2(0, 200));
}

TransformUI::~TransformUI()
{
}

void TransformUI::render_tick()
{
	ImGui::Text("TEST-TransformUI");
}