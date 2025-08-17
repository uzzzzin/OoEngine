#pragma once

class CImGuiMgr
	: public CSingleton<CImGuiMgr>
{
	SINGLETON(CImGuiMgr)
private:
	HWND	m_hMainWnd;
public:
	int init(HWND _hWnd);
	void tick();
};

