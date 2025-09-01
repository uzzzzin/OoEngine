#pragma once
#include "AssetUI.h"

class MaterialUI : 
	public AssetUI
{
private:
    int startOffset;
    int nextItemWidth;

    int maxParamItemWidth;
    int widthOffset;

public:
    virtual void render_tick() override;
    virtual void OnTargetChanged() override;

public:
    MaterialUI();
    ~MaterialUI();
};

