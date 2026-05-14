#include "pch.h"
#include "CNuttyTraceState.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CTransform.h>
#include <Engine/CAnimator2D.h>

#include <Scripts/CNuttyScript.h>

CNuttyTraceState::CNuttyTraceState()
	: CState(STATE_TYPE::NUTTYTRACESTATE)
	, m_targetGO(nullptr)
{
}

CNuttyTraceState::~CNuttyTraceState()
{
}

void CNuttyTraceState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"Trace");

	m_targetGO = CUR_LEVEL->FindGOByName(L"Haiku");
}

void CNuttyTraceState::finaltick()
{
	CNuttyScript* pScpt = GetOwnerObj()->GetScript<CNuttyScript>();

	Vec3 haikuPos = m_targetGO->Transform()->GetRelativePos();
	Vec3 nuttyPos = GetOwnerObj()->Transform()->GetRelativePos();
	Vec3 spawnPos = pScpt->GetSpawnPos();
	float boundaryX = pScpt->GetMoveBoundaryX();
	Vec2 detectRange = pScpt->GetPatrolRange();

	if (nuttyPos.x - haikuPos.x > 0) // Nutty가 Haiku보다 오른쪽에 있는 경우
	{
		pScpt->SetMoveDir(2); // 왼쪽으로 향해야 하이쿠를 따라 잡습니다
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-120.f, 0.f, 0.f));
	
		if (nuttyPos.x < spawnPos.x - boundaryX)
		{
			pScpt->ChangeMoveDir(); // Nutty가 바운더리를 벗어난 경우 -> 다시 Patrol 상태로
			ChangeState(L"Patrol");
		}
	}
	else // Nutty가 Haiku보다 왼쪽에 있는 경우
	{
		pScpt->SetMoveDir(1); // 오른쪽으로 향해야 하이쿠를 따라 잡습니다
		GetOwnerObj()->Movement()->SetVelocity(Vec3(120.f, 0.f, 0.f));

		if (nuttyPos.x > spawnPos.x + boundaryX)
		{
			pScpt->ChangeMoveDir(); // Nutty가 바운더리를 벗어난 경우 -> 다시 Patrol 상태로
			ChangeState(L"Patrol");
		}
	}

	// Trace 범위를 벗어난 경우
	if ((detectRange.x < abs(haikuPos.x - nuttyPos.x))) // 하이쿠와 nutty의 거리 차이가 범위보다 클 경우
		ChangeState(L"Patrol");
}

void CNuttyTraceState::Exit()
{
	GetOwnerObj()->GetScript<CNuttyScript>()->ResetDetectCooltime();
	GetOwnerObj()->GetScript<CNuttyScript>()->SetDetectCool(true);
}