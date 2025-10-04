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
	int WindowFullSizeX; // Full UI X 길이

	int			m_clickedTex; // Tex Setting
	TEX_PARAM	m_curClickedTexParam; // 현재 세팅하고 있는 Tex Param

public:
	void SetTargetGO(CGameObject* _GO) { m_TargetGO = _GO; }

public:
	// TexParam의 Texture를 교체할 때 반응하는 델리게이트 함수
	UINT OnTextureSelected(DWORD_PTR _Selected);

public:
	virtual void render_tick(); 
	
public:	
	DynamicMtrlSetting();
	~DynamicMtrlSetting();
};

