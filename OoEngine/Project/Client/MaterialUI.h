#pragma once
#include "AssetUI.h"

class MaterialUI : 
	public AssetUI
{
private:
    int         startOffset;
    int         nextItemWidth;
    int         windowFullSizeX;

    int         maxParamItemWidth;
    int         widthOffset;

    // 현재 클릭된 텍스쳐 Parameter
    TEX_PARAM   curClickedTexParam;

public:
    // TexParam의 Texture를 교체할 때 반응하는 델리게이트 함수
    UINT OnTextureSelected(DWORD_PTR _Selected);

public:
    virtual void render_tick() override;
    virtual void OnTargetChanged() override;

public:
    MaterialUI();
    ~MaterialUI();
};