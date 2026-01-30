#include "pch.h"
#include "Collider2DUI.h"

#include <Engine/CTransform.h>
#include <Engine/CCollider2D.h>

Collider2DUI::Collider2DUI()
	: ComponentUI("Collider2D", "##Collider2DUI", COMPONENT_TYPE::COLLIDER2D)
	, startOffset(120)
	, windowFullSizeX(0)
{
}

Collider2DUI::~Collider2DUI()
{
}

void Collider2DUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	CCollider2D* pCollider = GetTarget()->Collider2D();
	assert(pCollider);

	Vec2 vOffsetPos = pCollider->GetOffsetPos();
	Vec2 vOffsetScale = pCollider->GetOffsetScale();
	float vOffsetRotate = pCollider->GetOffsetRotationZ();
	bool bAbsolute = pCollider->IsAbsolute();
	bool bActive = pCollider->IsActive();

	Vec3 vFinalPos = GetTarget()->Collider2D()->GetColliderFinalPos();
	Vec3 vFinalScale = GetTarget()->Collider2D()->GetColliderFinalScale();

	float ScaleDragSpeed = 1.f;
	if (false == bAbsolute)
	{
		ScaleDragSpeed = 0.01f;
	}

	ImGui::Text("Offset Position");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	if (ImGui::DragFloat2("##Collider2DOffsetPos", vOffsetPos, ScaleDragSpeed))
		pCollider->SetOffsetPos(vOffsetPos);


	ImGui::Text("Offset Scale");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	if (ImGui::DragFloat2("##Collider2DOffsetScale", vOffsetScale, ScaleDragSpeed))
		pCollider->SetOffsetScale(vOffsetScale);

	ImGui::Text("Offset Rotate(Z)");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	if (ImGui::DragFloat("##Collider2DOffsetRotateZ", &vOffsetRotate, ScaleDragSpeed))
		pCollider->SetOffsetRotationZ(vOffsetRotate);

	ImGui::Text("Absolute");
	ImGui::SameLine(startOffset);
	if (ImGui::Checkbox("##Collider2DAbsolute", &bAbsolute))
		pCollider->SetAbsolute(bAbsolute);

	ImGui::Text("FinalPos");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputFloat3("##Collider2DFinalPos", vFinalPos, 0, ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("FinalScale");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputFloat3("##Collider2DFinalScale", vFinalScale, 0, ImGuiInputTextFlags_ReadOnly);
}