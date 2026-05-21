#include "pch.h"
#include "CHaikuIdleState.h"

#include <Engine/CKeyMgr.h>
#include <Engine/CAnimator2D.h>
#include <Engine/CMovement.h>


CHaikuIdleState::CHaikuIdleState()
	:CState(STATE_TYPE::HAIKUIDLESTATE)
{
}

CHaikuIdleState::~CHaikuIdleState()
{
}

void CHaikuIdleState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"Idle", true);
}

void CHaikuIdleState::Exit()
{
}

void CHaikuIdleState::finaltick()
{
	// 플랫폼 높이 차이로 떨어지는 중일 때
	if (false == GetOwnerObj()->Movement()->IsGround())
	{
		ChangeState(L"JumpFall");
	}

	// 대쉬
	if (KEY_TAP(KEY::C))
	{
		ChangeState(L"Dash");
	}

	// 일반 공격
	if (KEY_TAP(KEY::X))
	{
		ChangeState(L"IdleAttack");
	}

	// 좌, 우 걷기
	if (KEY_NONE(KEY::SPACE) && (KEY_TAP(KEY::LEFT) || KEY_TAP(KEY::RIGHT) || KEY_PRESSED(KEY::LEFT) || KEY_PRESSED(KEY::RIGHT)))
	{
		ChangeState(L"Walk");
	}

	// 점프
	if (KEY_TAP(KEY::SPACE)) // || KEY_PRESSED(KEY::SPACE)
	{
		ChangeState(L"JumpRise");
	}
}

void CHaikuIdleState::SaveToFile(FILE* _File)
{
}

void CHaikuIdleState::LoadFromFile(FILE* _File)
{
}