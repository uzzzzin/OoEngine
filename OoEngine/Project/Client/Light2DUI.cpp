#include "pch.h"
#include "Light2DUI.h"

#include <Engine/CLight2D.h>

Light2DUI::Light2DUI()
	: ComponentUI("Light2D", "##Light2DUI", COMPONENT_TYPE::LIGHT2D)
	, startOffset(125)
	, windowFullSizeX(0)
{
}

Light2DUI::~Light2DUI()
{
}

void Light2DUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	CLight2D* pLight2D = GetTarget()->Light2D();
	const tLightInfo& Info = pLight2D->GetLightInfo();

	//! Light Type
	ImGui::Text("Light Type");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

	const char* arrLightType[] = { "Directional Light", "Point Light", "Spot Light" };
	if (ImGui::BeginCombo("##Light2DType", arrLightType[Info.LightType], 0))
	{
		for (int i = 0; i < 3; ++i)
		{
			const bool is_selected = Info.LightType == i;
			if (ImGui::Selectable(arrLightType[i], is_selected))
			{
				pLight2D->SetLightType((LIGHT_TYPE)i);
			}
		}
		ImGui::EndCombo();
	}

	//! Radius(Range) - Point, Spot만 해당됨.
	bool IsPointOrSpot = ((Info.LightType == (int)LIGHT_TYPE::POINT) || (Info.LightType == (int)LIGHT_TYPE::SPOT));
	float radius = Info.fRadius;
	ImGui::BeginDisabled(!IsPointOrSpot);
	{
		ImGui::Text("Range");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

		if (ImGui::DragFloat("##Light Radius", &radius))
		{
			if (radius <= 0)
				radius = 1;

			pLight2D->SetRadius(radius);
		}
	}
	ImGui::EndDisabled();

	//! Angle - Only Spotlight에서만 해당됨.
	bool IsSpot = (Info.LightType == (UINT)LIGHT_TYPE::SPOT);
	float angle = Info.fAngle;
	ImGui::BeginDisabled(!IsSpot);
	{
		ImGui::Text("SpotLight Angle");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

		if (ImGui::DragFloat("##SpotLightAngle", &angle))
		{
			pLight2D->SetAngle(angle);
		}
	}
	ImGui::EndDisabled();

	//! Light Color - Diffuse Color
	ImGui::Text("Light Color");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::ColorEdit3("##Lighr2DColor", Info.vColor);

	//! Light Ambient
	ImGui::Text("Light Ambient");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::ColorEdit3("##Light2DAmbient", Info.vAmbient);

}