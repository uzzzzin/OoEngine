#include "pch.h"
#include "CEngine.h"

CEngine::CEngine()
	: m_hMainWnd(nullptr)
	, m_vResolution()
{

}

CEngine::~CEngine()
{

}

void CEngine::Init(HWND _hWnd, Vec2 _vResolution)
{
	m_hMainWnd = _hWnd;
	m_vResolution = _vResolution;

	RECT rt = { 0, 0, (int)m_vResolution.x, (int)m_vResolution.y };
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, false);
	SetWindowPos(m_hMainWnd, nullptr,0.f, 0.f, rt.right - rt.left, rt.bottom - rt.top, 0); // 두번째 인자 : 윈도우 창 시작 위치
}

void CEngine::tick()
{
	int test = 0;
	// Commit Test !!
}
