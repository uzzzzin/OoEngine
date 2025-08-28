#pragma once
#include "AssetUI.h"
class ComputerShaderUI :
    public AssetUI
{
private:
	int startOffset;
	int nextItemWidth;

public:
	virtual void render_tick() override;

public:
	ComputerShaderUI();
	~ComputerShaderUI();
};

