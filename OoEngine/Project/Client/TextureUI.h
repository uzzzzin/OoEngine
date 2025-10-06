#pragma once
#include "AssetUI.h"
class TextureUI :
	public AssetUI
{
private:
	int startOffset;
	int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
	virtual void render_tick() override;

public:
	TextureUI();
	~TextureUI();
};

