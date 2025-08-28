#pragma once
#include "AssetUI.h"
class PrefabUI :
    public AssetUI
{
private:
	int startOffset;
	int nextItemWidth;

public:
	virtual void render_tick() override;

public:
	PrefabUI();
	~PrefabUI();
};