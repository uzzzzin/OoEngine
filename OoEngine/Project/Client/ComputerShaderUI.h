#pragma once
#include "AssetUI.h"
class ComputerShaderUI :
    public AssetUI
{
private:
	int startOffset;
	int windowFullSizeX;

public:
	virtual void render_tick() override;

public:
	ComputerShaderUI();
	~ComputerShaderUI();
};

