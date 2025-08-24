#pragma once
#include "AssetUI.h"
class ComputerShaderUI :
    public AssetUI
{
private:

public:
	virtual void render_tick() override;

public:
	ComputerShaderUI();
	~ComputerShaderUI();
};

