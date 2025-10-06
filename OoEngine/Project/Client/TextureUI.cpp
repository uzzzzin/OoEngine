#include "pch.h"
#include "TextureUI.h"

#include <Engine/CTexture.h>

TextureUI::TextureUI()
	: AssetUI("TextureUI", "##TextureUI", ASSET_TYPE::TEXTURE)
    , startOffset(120)
    , windowFullSizeX(0)
{
}

TextureUI::~TextureUI()
{
}

void TextureUI::render_tick()
{
    windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

    Ptr<CTexture> pTexture = dynamic_cast<CTexture*>(GetTarget().Get());
    assert(pTexture.Get());

    // 원본 텍스쳐 사이즈
    float tex_width = pTexture->GetWidth();
    float tex_height = pTexture->GetHeight();
    float ratio = tex_height / tex_width;

    // Texture Name
    ImGui::Text("Name");
    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
    string strTexKey = ToString(pTexture->GetKey());
    ImGui::InputText("##TextureUIName", (char*)strTexKey.c_str(), strTexKey.capacity(), ImGuiInputTextFlags_ReadOnly);

    // Resolution
    ImGui::Text("Resolution");
    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

    char buffer[256] = {};
    sprintf_s(buffer, 256, "%.0f X %.0f", tex_width, tex_height);
    ImGui::InputText("##Texture Size", buffer, IM_ARRAYSIZE(buffer), ImGuiInputTextFlags_ReadOnly);

    ImVec2 uv_min = ImVec2(0.0f, 0.0f); // Top-left
    ImVec2 uv_max = ImVec2(1.0f, 1.0f); // Lower-right

    // UI에 보여질 텍스쳐 사이즈
    float render_width = 300.f;
    float render_height = render_width * ratio;

    ImGui::Image(pTexture->GetSRV().Get(), ImVec2(render_width, render_height), uv_min, uv_max);
}