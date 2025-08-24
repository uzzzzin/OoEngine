#pragma once
#include "AssetUI.h"
class PrefabUI :
    public AssetUI
{
private:

public:
	virtual void render_tick() override;

public:
	PrefabUI();
	~PrefabUI();
};