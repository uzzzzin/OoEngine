#include "pch.h"
#include "CHaikuJumpRiseState.h"

#include <Engine/CTimeMgr.h>
#include <Engine/CKeyMgr.h>

#include <Engine/CAnimator2D.h>
#include <Engine/CMovement.h>
#include <Engine/CCollider2D.h>

CHaikuJumpRiseState::CHaikuJumpRiseState()
	:CState(STATE_TYPE::HAIKUJUMPRISESTATE)
	, m_duration(1.f)
	, m_accTime(0.f)
	, m_jumpAccel(450.f)
{
}

CHaikuJumpRiseState::~CHaikuJumpRiseState()
{
}

void CHaikuJumpRiseState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"JumpRise", true);

	GetOwnerObj()->Movement()->SetGround(false);
	GetOwnerObj()->Movement()->SetVelocity(Vec3(0, 250, 0));
}

void CHaikuJumpRiseState::finaltick()
{
	// ===== JumpFall 조건 ======
	// 1. 점프 지속시간이 끝났을 때
	// 2. 점프키 릴리즈 되었을 때
	// 3. 천장에 부딪혔을 때
	// ==========================

	if (m_accTime < m_duration)
	{
		Vec3 vVelo = GetOwnerObj()->Movement()->GetVelocity();

		if (KEY_PRESSED(KEY::SPACE)) // 점프중이에요
		{
			// 점프중 -> 위로 올려줌
			GetOwnerObj()->Movement()->SetVelocity(Vec3(vVelo.x, vVelo.y + m_jumpAccel * DT, vVelo.z));
			//GetOwnerObj()->Movement()->SetVelocity(Vec3(vVelo.x, vVelo.y + 0.5f, vVelo.z));

			// 점프중 -> 좌,우 이동
			if (KEY_PRESSED(KEY::LEFT))
			{
				GetOwnerObj()->Movement()->AddForce(Vec3(-170.f, 20.f, 0.f));
			}

			if (KEY_PRESSED(KEY::RIGHT))
			{
				GetOwnerObj()->Movement()->AddForce(Vec3(170.f, 20.f, 0.f));
			}
		}

		if (KEY_RELEASED(KEY::SPACE)) // 조건 2
		{
			ChangeState(L"JumpFall");
		}

		m_accTime += DT;
	}
	else // 조건 1
	{
		ChangeState(L"JumpFall");
	}

	if (LAST_COL_DIR::DOWN == GetOwnerObj()->Collider2D()->GetLastColDir()) // 조건 3
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(0, 0, 0));
		ChangeState(L"JumpFall");
	}

	if ((KEY_TAP(KEY::UP) || KEY_PRESSED(KEY::UP)) && (KEY_PRESSED(KEY::X)))
	{
		ChangeState(L"JumpRiseUpAttack");
	}

	if ((KEY_TAP(KEY::DOWN) || KEY_PRESSED(KEY::DOWN)) && (KEY_PRESSED(KEY::X)))
	{
		ChangeState(L"JumpRiseDownAttack");
	}

	if ((KEY_NONE(KEY::UP)) && (KEY_NONE(KEY::DOWN)) && (KEY_PRESSED(KEY::X)))
	{
		ChangeState(L"JumpRiseIdleAttack");
	}
}

void CHaikuJumpRiseState::Exit()
{
	m_accTime = 0;
}


void CHaikuJumpRiseState::SaveToFile(FILE* _File)
{
}

void CHaikuJumpRiseState::LoadFromFile(FILE* _File)
{
}