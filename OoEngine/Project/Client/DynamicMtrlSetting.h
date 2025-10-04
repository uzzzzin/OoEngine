#pragma once
#include "EditorUI.h"

class DynamicMtrlSetting
	: public EditorUI
{
private:
	CGameObject* m_TargetGO;

	// UI Setting
	int startOffset;
	int nextItemWidth;
	int WindowFullSizeX; // Full UI X ±Ê¿Ã

public:
	void SetTargetGO(CGameObject* _GO) { m_TargetGO = _GO; }

public:
	virtual void render_tick(); 
	
public:	
	DynamicMtrlSetting();
	~DynamicMtrlSetting();
};

