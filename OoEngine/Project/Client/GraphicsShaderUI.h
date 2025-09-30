#pragma once
#include "AssetUI.h"
class GraphicsShaderUI :
    public AssetUI
{
private:
	int startOffset;
	int nextItemWidth;

	int WindowFullSizeX; // Full UI X 길이

	// 현재 변경할 Description의 Param Enum값
	SCALAR_PARAM curChangeDescParam;
	TEX_PARAM curChangeDescTexParam;

public:
	virtual void render_tick() override;
public:
	GraphicsShaderUI();
	~GraphicsShaderUI();
};