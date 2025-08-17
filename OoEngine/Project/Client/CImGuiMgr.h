#pragma once
class EditorUI;

class CImGuiMgr
	: public CSingleton<CImGuiMgr>
{
	SINGLETON(CImGuiMgr)

private:
	HWND					m_hMainWnd;
	map<string, EditorUI*>	m_MapEditorUI;

	bool					m_bDemo; // Demo ²°ÄÑ

private:
	void CreateEditorUI();

public:
	int init(HWND _hWnd);
	void tick();
};

