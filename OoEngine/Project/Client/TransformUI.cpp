#include "pch.h"
#include "TransformUI.h"

#include <Engine/CTransform.h>

TransformUI::TransformUI()
	: ComponentUI("Transform", "##TransformUI", COMPONENT_TYPE::TRANSFORM)
	, startOffset(100)
	, windowFullSizeX(0)
{
}

TransformUI::~TransformUI()
{
}

void TransformUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	int idx = GetTarget()->GetLayerIdx();
	ImGui::Text("LayerIdx");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputInt("##GoLayerIdx", &idx, 0, ImGuiInputTextFlags_ReadOnly);

	Vec3 vPos = GetTarget()->Transform()->GetRelativePos();
	Vec3 vScale = GetTarget()->Transform()->GetRelativeScale();
	Vec3 vRotation = GetTarget()->Transform()->GetRelativeRotation();

	Vec3 vWorldPos = GetTarget()->Transform()->GetWorldPos();

	ImGui::BeginDisabled(true);
	ImGui::Text("World Pos");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputFloat3("##TransformWorldPos", vWorldPos, 0, ImGuiInputTextFlags_ReadOnly);
	ImGui::EndDisabled();

	ImGui::Text("Position");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	if (ImGui::DragFloat3("##Position", vPos))
		GetTarget()->Transform()->SetRelativePos(vPos);

	ImGui::Text("Scale");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	if (ImGui::DragFloat3("##Scale", vScale))
		GetTarget()->Transform()->SetRelativeScale(vScale);

	ImGui::Text("Rotation");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	vRotation = (vRotation / XM_PI) * 180.f;
	if (ImGui::DragFloat3("##Rotation", vRotation))
	{
		vRotation = (vRotation / 180.f) * XM_PI;
		GetTarget()->Transform()->SetRelativeRotation(vRotation);
	}

	bool Absolute = GetTarget()->Transform()->IsAbsolute();

	ImGui::Text("Absolute");
	ImGui::SameLine(startOffset);
	if (ImGui::Checkbox("##Absolute", &Absolute))
	{
		GetTarget()->Transform()->SetAbsolute(Absolute);
	}
}