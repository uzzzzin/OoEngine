#pragma once
#include "AssetUI.h"
class FSMUI :
    public AssetUI
{
public:
	virtual void render_tick() override;

public:
	FSMUI();
	~FSMUI();
};

