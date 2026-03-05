#include "pch.h"
#include "CTiredTireIdleState.h"

#include <Engine/CAnimator2D.h>

CTiredTireIdleState::CTiredTireIdleState()
	: CState(STATE_TYPE::TIREDTIREIDLESTATE)
{
}

CTiredTireIdleState::~CTiredTireIdleState()
{
}

void CTiredTireIdleState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"Idle", true);
}

void CTiredTireIdleState::finaltick()
{
}

void CTiredTireIdleState::Exit()
{
}