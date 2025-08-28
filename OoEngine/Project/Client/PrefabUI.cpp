#include "pch.h"
#include "PrefabUI.h"

#include <Engine/CPrefab.h>

PrefabUI::PrefabUI()
	: AssetUI("PrefabUI", "##PrefabUI", ASSET_TYPE::PREFAB)
	, startOffset(120)
	, nextItemWidth(160)
{
}

PrefabUI::~PrefabUI()
{
}

void PrefabUI::render_tick()
{
	Ptr<CPrefab> pPrefab = dynamic_cast<CPrefab*>(GetTarget().Get());
	assert(pPrefab.Get());

	// Name
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	string strKey = ToString(pPrefab->GetKey());
	ImGui::InputText("##PrefabUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);
}