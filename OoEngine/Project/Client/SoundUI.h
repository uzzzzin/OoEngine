#pragma once
#include "AssetUI.h"
class SoundUI :
    public AssetUI
{
private:

public:
	virtual void render_tick() override;

public:
	SoundUI();
	~SoundUI();
};

