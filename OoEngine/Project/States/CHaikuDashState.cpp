#include "pch.h"
#include "CHaikuDashState.h"
#include <Scripts/CHaikuScript.h>

CHaikuDashState::CHaikuDashState()
	: CState(STATE_TYPE::HAIKUDASHSTATE)
	, duration(0.18f)
	, accTime(0)
	, m_DashLength(80.f)
	, m_DashSpeed(0)
{
}

CHaikuDashState::~CHaikuDashState()
{
}

void CHaikuDashState::Enter()
{
	accTime = 0;
	m_DashSpeed = m_DashLength / duration;

	GetOwnerObj()->Animator2D()->Play(L"Dash");

	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	if (2 == pScpt->GetCurWalkDir()) // 왼쪽
	{
		afterDashPos = Vec3(GetOwnerObj()->Transform()->GetRelativePos().x - m_DashLength,
			GetOwnerObj()->Transform()->GetRelativePos().y, GetOwnerObj()->Transform()->GetRelativePos().z);
	}
	else if (1 == pScpt->GetCurWalkDir()) // 오른쪽
	{
		afterDashPos = Vec3(GetOwnerObj()->Transform()->GetRelativePos().x + m_DashLength,
			GetOwnerObj()->Transform()->GetRelativePos().y, GetOwnerObj()->Transform()->GetRelativePos().z);
	}
}

void CHaikuDashState::finaltick()
{
	Vec3 pPos = GetOwnerObj()->Transform()->GetRelativePos();

	if (duration >= accTime)
	{
		CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();

		Vec3 dir = Vec3(afterDashPos.x - pPos.x, 0, 0);
		dir.Normalize();
		pPos += dir * m_DashSpeed * DT;

		GetOwnerObj()->Transform()->SetRelativePos(pPos);
		accTime += DT;
	}
	else // 대시 끝
	{
		if ((KEY_PRESSED(KEY::RIGHT)) || (KEY_PRESSED(KEY::LEFT)))
		{
			ChangeState(L"Walk");
		}
		else if ((KEY_NONE(KEY::RIGHT)) || (KEY_NONE(KEY::LEFT)))
		{
			ChangeState(L"Idle");
		}
	}
}

void CHaikuDashState::Exit()
{
}

void CHaikuDashState::SaveToFile(FILE* _File)
{
}

void CHaikuDashState::LoadFromFile(FILE* _File)
{
}