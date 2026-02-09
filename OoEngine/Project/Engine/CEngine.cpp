#include "pch.h"
#include "CEngine.h"

#include "CDevice.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CPathMgr.h"
#include "CAssetMgr.h"
#include "CLevelMgr.h"
#include "CTaskMgr.h"
#include "CGC.h"
#include "CRenderMgr.h"
#include "CCollisionMgr.h"
#include "CSoundMgr.h"

CEngine::CEngine()
	: m_hMainWnd(nullptr)
	, m_Resolution()
{

}

CEngine::~CEngine()
{
	int a = 0;
}

int CEngine::init(HWND _hWnd, Vec2 _Resolution)
{
	m_hMainWnd = _hWnd;
	m_Resolution = _Resolution;

	RECT rt = { 0, 0, (int)m_Resolution.x, (int)m_Resolution.y };
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, false);
	SetWindowPos(m_hMainWnd, nullptr,0, 0, rt.right - rt.left, rt.bottom - rt.top, 0); // 두번째 인자 : 윈도우 창 시작 위치
	
	// SoundMgr 초기화
	CSoundMgr::GetInst()->init();

	if (FAILED(CDevice::GetInst()->init(m_hMainWnd, m_Resolution)))
	{
		MessageBox(nullptr, L"Device 초기화 실패", L"초기화 실패", MB_OK);
		return E_FAIL;
	}

	//! Manager Initialize
	CPathMgr::init();
	CTimeMgr::GetInst()->init();
	CKeyMgr::GetInst()->init();
	CAssetMgr::GetInst()->init();
	CRenderMgr::GetInst()->init();
	CLevelMgr::GetInst()->init();
	
	return S_OK;
}

void CEngine::tick()
{
	//! Manager Tick (Update)
	CTimeMgr::GetInst()->tick();
	CKeyMgr::GetInst()->tick();
	CSoundMgr::GetInst()->tick();
	CAssetMgr::GetInst()->tick();

	//! Level Update
	CLevelMgr::GetInst()->tick();
	CCollisionMgr::GetInst()->tick();
	CRenderMgr::GetInst()->tick();

	// GC
	CGC::GetInst()->tick();

	CTaskMgr::GetInst()->tick(); // Tick 마지막에서 동기화 작업

	DebugFunctionCheck();
}

void CEngine::DebugFunctionCheck()
{
	if (KEY_TAP(KEY::O))
	{
		CRenderMgr::GetInst()->IsDebugOption() ? CRenderMgr::GetInst()->SetDebugOption(false) : CRenderMgr::GetInst()->SetDebugOption(true);
		CCollisionMgr::GetInst()->IsDebugOption() ? CCollisionMgr::GetInst()->SetDebugOption(false) : CCollisionMgr::GetInst()->SetDebugOption(true);
	}
}