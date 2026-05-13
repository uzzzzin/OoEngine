#include "pch.h"
#include "CNuttyDetectState.h"

#include <Engine/CTimeMgr.h>
#include <Engine/CAnimator2D.h>

// Nutty Detect State는 Detect 애니메이션 재생, 움직임 멈춤 진행
// 애니메이션 재생이 끝나면 Trace State로 전환.

CNuttyDetectState::CNuttyDetectState()
	: CState(STATE_TYPE::NUTTYDETECTSTATE)
	, m_duration(0.5f)
	, m_accTime(0.f)
{
}

CNuttyDetectState::~CNuttyDetectState()
{
}

void CNuttyDetectState::Enter()
{
	m_accTime = 0.f;
	GetOwnerObj()->Animator2D()->Play(L"Detect", false);
}

void CNuttyDetectState::finaltick()
{
	m_accTime += DT;

	if (m_accTime > m_duration)
	{
		ChangeState(L"Trace");
	}
}

void CNuttyDetectState::Exit()
{
}