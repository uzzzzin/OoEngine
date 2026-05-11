#include "pch.h"
#include "CTiredTireDieState.h"

#include <Engine/CTimeMgr.h>

CTiredTireDieState::CTiredTireDieState()
	: CState(STATE_TYPE::TIREDTIREDIESTATE)
	, m_accTime(0.f)
	, m_dieDelayTime(0.2f)
{
}

CTiredTireDieState::~CTiredTireDieState()
{
}

void CTiredTireDieState::Enter()
{
	m_accTime = 0;
}

void CTiredTireDieState::finaltick()
{
	m_accTime += DT;

	if (m_accTime >= m_dieDelayTime)
		GamePlayStatic::DestroyGameObject(GetOwnerObj());
}

void CTiredTireDieState::Exit()
{
}
