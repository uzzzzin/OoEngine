#include "pch.h"
#include "PrefabUI.h"

#include <Engine/CPrefab.h>

PrefabUI::PrefabUI()
	: AssetUI("PrefabUI", "##PrefabUI", ASSET_TYPE::PREFAB)
	, startOffset(120)
	, windowFullSizeX(0)
{
}

PrefabUI::~PrefabUI()
{
}

void PrefabUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	Ptr<CPrefab> pPrefab = dynamic_cast<CPrefab*>(GetTarget().Get());
	assert(pPrefab.Get());

	// Name
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	string strKey = ToString(pPrefab->GetKey());
	ImGui::InputText("##PrefabUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);
}