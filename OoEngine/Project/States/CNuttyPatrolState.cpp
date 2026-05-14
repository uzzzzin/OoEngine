#include "pch.h"
#include "CNuttyPatrolState.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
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

	Vec3 curPos = GetOwnerObj()->Transform()->GetRelativePos();
	Vec3 spawnPos = pScpt->GetSpawnPos();
	float boundaryX = pScpt->GetMoveBoundaryX();

	// 기본 직진
	if (2 == pScpt->GetMoveDir()) // 왼쪽으로 가고 있어요
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-80.f, 0.f, 0.f));

		// 바운더리를 벗어나면 방향 변경
		if (curPos.x < spawnPos.x - boundaryX)
			pScpt->ChangeMoveDir();

	}
	else // 오른쪽으로 가고 있어요
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(80.f, 0.f, 0.f));

		// 바운더리를 벗어나면 방향 변경
		if (curPos.x > spawnPos.x + boundaryX)
			pScpt->ChangeMoveDir();
	}

	// Trace 감지 쿨타임이 아닐 때
	if (false == pScpt->GetDetectCool())
	{
		// Haiku가 Patrol 범위 안에 들어왔는지 감지하기
		Vec2 detectRange = pScpt->GetPatrolRange();
		Vec3 haikuCurPos = CUR_LEVEL->FindGOByName(L"Haiku")->Transform()->GetRelativePos();

		if ((detectRange.x > abs(haikuCurPos.x - curPos.x)) && (detectRange.y > abs(haikuCurPos.y - curPos.y))) // 하이쿠와 nutty의 거리 차이가 범위보다 작을 경우
		{
			ChangeState(L"Detect");
		}
	}
}

void CNuttyPatrolState::Exit()
{
}