#include "pch.h"
#include "ComputerShaderUI.h"

#include <Engine/CComputeShader.h>

ComputerShaderUI::ComputerShaderUI()
	: AssetUI("ComputerShaderUI", "##ComputerShaderUI", ASSET_TYPE::COMPUTE_SHADER)
	, startOffset(120)
	, nextItemWidth(200)
{
}

ComputerShaderUI::~ComputerShaderUI()
{
}

void ComputerShaderUI::render_tick()
{
	Ptr<CComputeShader> pComputerShader = dynamic_cast<CComputeShader*>(GetTarget().Get());
	assert(pComputerShader.Get());

	// Name
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	string strKey = ToString(pComputerShader->GetKey());
	ImGui::InputText("##ComputerShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);
}