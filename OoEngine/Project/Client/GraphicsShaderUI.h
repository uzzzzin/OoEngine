#pragma once
#include "AssetUI.h"
class GraphicsShaderUI :
    public AssetUI
{
private:

public:
	virtual void render_tick() override;

public:
	GraphicsShaderUI();
	~GraphicsShaderUI();
};

