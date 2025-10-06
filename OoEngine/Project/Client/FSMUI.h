#pragma once
#include "AssetUI.h"
class FSMUI :
    public AssetUI
{
private:
	int startOffset;
	int windowFullSizeX; // Full UI X ±Ê¿Ã

	string m_AddStateKey;
	string m_ClickedKey;
public:
	UINT OnSelectedState(DWORD_PTR _Selected);
public:
	virtual void render_tick() override;

public:
	FSMUI();
	~FSMUI();
};

