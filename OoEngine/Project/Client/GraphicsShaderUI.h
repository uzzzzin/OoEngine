#pragma once
#include "AssetUI.h"
class GraphicsShaderUI :
    public AssetUI
{
private:
	int startOffset;
	int nextItemWidth;

	// 현재 변경할 Description의 Param Enum값
	SCALAR_PARAM curChangeDescParam;

public:
	virtual void render_tick() override;
public:
	GraphicsShaderUI();
	~GraphicsShaderUI();
};

