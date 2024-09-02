#pragma once

class CEngine
	: public CSingleton<CEngine>
{
	SINGLETON(CEngine);

private:
	HWND		m_hMainWnd;	// 메인 윈도우 핸들
	Vec2		m_Resolution;	// 가로 세로 해상도

public:
	HWND GetMainWind() { return m_hMainWnd; }

	void DebugFunctionCheck();
public:
	int	init(HWND _hWnd, Vec2 _Resolution);
	void tick();
};

