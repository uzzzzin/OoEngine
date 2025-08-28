#include "pch.h"
#include "GraphicsShaderUI.h"

#include <Engine/CGraphicsShader.h>

GraphicsShaderUI::GraphicsShaderUI()
	: AssetUI("GraphicsShader", "##GraphicsShader", ASSET_TYPE::GRAPHICS_SHADER)
    , startOffset(120)
    , nextItemWidth(200)
{
}

GraphicsShaderUI::~GraphicsShaderUI()
{
}

void GraphicsShaderUI::render_tick()
{
	Ptr<CGraphicsShader> pGraphicsShader = dynamic_cast<CGraphicsShader*>(GetTarget().Get());
	assert(pGraphicsShader.Get());

	// Name
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	string strKey = ToString(pGraphicsShader->GetKey());
	ImGui::InputText("##GraphicsShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);
}