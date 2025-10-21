#pragma once

class EditorUI;

typedef UINT(EditorUI::* UI_DELEGATE)(void);
typedef UINT(EditorUI::* UI_DELEGATE_PARAM1)(DWORD_PTR);
typedef UINT(EditorUI::* UI_DELEGATE_PARAM2)(DWORD_PTR, DWORD_PTR);

class CImGuiMgr
	: public CSingleton<CImGuiMgr>
{
	SINGLETON(CImGuiMgr)

private:
	HWND					m_hMainWnd;
	map<string, EditorUI*>	m_MapEditorUI; // key는 ##ID가 붙지 않은 Title

	bool					m_bDemo; // Demo 껐켜

	HANDLE					m_hndNotify;

private:
	void CreateEditorUI();
	void ObserveContentFolder();

public:
	//
	template<typename T>
	T* FindEditorUI(const string& _strTitle);

public:
	int init(HWND _hWnd);
	void tick();
};

template<typename T>
inline T* CImGuiMgr::FindEditorUI(const string& _strTitle)
{
	map<string, EditorUI*>::iterator iter = m_MapEditorUI.find(_strTitle);

	if (iter == m_MapEditorUI.end())
		return nullptr;

	T* pUI = dynamic_cast<T*>(iter->second);

	return pUI;
}
