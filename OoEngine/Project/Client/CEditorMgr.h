#pragma once

enum EDITOR_GO
{
	EDITOR_CAM,
};

class CEditorMgr
	: public CSingleton<CEditorMgr>
{
	SINGLETON(CEditorMgr)
		 
private:
	vector<CGameObject*> m_vecEditorGO; // EDITOR_GO Enum과 인덱스 대응

public:
	CGameObject* GetEditorGO(EDITOR_GO _GO) { return m_vecEditorGO[_GO]; }

public:
	// 인자로 들어온 레이어 넘버에 해당하는 레이어만 렌더하는 함수
	// -1 : 모두 렌더링
	// 0-31 : 각 레이어 렌더링 
	void RenderLayer(int _LayerIdx);

public:
	void init();
	void tick();
};
