#include "pch.h"
#include "CNuttyPatrolState.h"

#include <Engine/CAnimator2D.h>

CNuttyPatrolState::CNuttyPatrolState()
	: CState(STATE_TYPE::NUTTYPATROLSTATE)
{
}

CNuttyPatrolState::~CNuttyPatrolState()
{
}

void CNuttyPatrolState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"Patrol");
}

void CNuttyPatrolState::finaltick()
{

}

void CNuttyPatrolState::Exit()
{
}