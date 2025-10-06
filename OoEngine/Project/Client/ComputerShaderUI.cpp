#include "pch.h"
#include "ComputerShaderUI.h"

#include <Engine/CComputeShader.h>

ComputerShaderUI::ComputerShaderUI()
	: AssetUI("ComputerShaderUI", "##ComputerShaderUI", ASSET_TYPE::COMPUTE_SHADER)
	, startOffset(120)
	, windowFullSizeX(0)
{
}

ComputerShaderUI::~ComputerShaderUI()
{
}

void ComputerShaderUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	Ptr<CComputeShader> pComputerShader = dynamic_cast<CComputeShader*>(GetTarget().Get());
	assert(pComputerShader.Get());

	// Name
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	string strKey = ToString(pComputerShader->GetKey());
	ImGui::InputText("##ComputerShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);
}