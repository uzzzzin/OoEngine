#include "pch.h"
#include "CNuttyDieState.h"

#include <Engine/CTimeMgr.h>

CNuttyDieState::CNuttyDieState()
	: CState(STATE_TYPE::NUTTYDIESTATE)
	, m_accTime(0.f)
	, m_dieDelayTime(0.4f)
{
}

CNuttyDieState::~CNuttyDieState()
{
}

void CNuttyDieState::Enter()
{
	m_accTime = 0;
}

void CNuttyDieState::finaltick()
{
	m_accTime += DT;

	if (m_accTime >= m_dieDelayTime)
		GamePlayStatic::DestroyGameObject(GetOwnerObj());
}

void CNuttyDieState::Exit()
{
}