#pragma once
#include "AssetUI.h"
class GraphicsShaderUI :
    public AssetUI
{
private:
	int startOffset;
	int nextItemWidth;

public:
	virtual void render_tick() override;

public:
	GraphicsShaderUI();
	~GraphicsShaderUI();
};

