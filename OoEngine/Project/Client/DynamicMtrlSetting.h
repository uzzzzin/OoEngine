#pragma once
#include "EditorUI.h"

class DynamicMtrlSetting
	: public EditorUI
{
private:
	CGameObject* m_TargetGO;

public:
	void SetTargetGO(CGameObject* _GO) { m_TargetGO = _GO; }

public:
	virtual void render_tick(); 
	
public:	
	DynamicMtrlSetting();
	~DynamicMtrlSetting();
};

