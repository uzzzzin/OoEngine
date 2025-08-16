#pragma once

class CEditorMgr
	: public CSingleton<CEditorMgr>
{
	SINGLETON(CEditorMgr)
		 
private:
	vector<CGameObject*> m_vecEditorGO;

public:
	void init();
	void tick();
};
