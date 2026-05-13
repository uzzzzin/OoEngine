#include "pch.h"
#include "CNuttyPatrolState.h"

#include <Engine/CAnimator2D.h>
#include <Engine/CMovement.h>

#include <Scripts/CNuttyScript.h>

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
	CNuttyScript* pScpt = GetOwnerObj()->GetScript<CNuttyScript>();

	if (2 == pScpt->GetMoveDir()) // 왼쪽으로 가고 있어요
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-80.f, 0.f, 0.f));

		float v0 = GetOwnerObj()->Transform()->GetRelativePos().x;
		float v1 = pScpt->GetSpawnPos().x;
		float v2 = pScpt->GetMoveBoundaryX();

		// 바운더리를 벗어나면 방향 변경
		if (GetOwnerObj()->Transform()->GetRelativePos().x < pScpt->GetSpawnPos().x - pScpt->GetMoveBoundaryX())
			pScpt->ChangeMoveDir();

	}
	else // 오른쪽으로 가고 있어요
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(80.f, 0.f, 0.f));

		// 바운더리를 벗어나면 방향 변경
		if (GetOwnerObj()->Transform()->GetRelativePos().x > pScpt->GetSpawnPos().x + pScpt->GetMoveBoundaryX())
			pScpt->ChangeMoveDir();
	}
}

void CNuttyPatrolState::Exit()
{
}