#pragma once
#include "AssetUI.h"

class MaterialUI : 
	public AssetUI
{
private:

public:
    virtual void render_tick() override;

public:
    MaterialUI();
    ~MaterialUI();
};

