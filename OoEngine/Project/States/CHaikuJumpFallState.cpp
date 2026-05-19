#include "pch.h"
#include "CHaikuJumpFallState.h"

#include <Engine/CKeyMgr.h>
#include <Engine/CAnimator2D.h>
#include <Engine/CMovement.h>

CHaikuJumpFallState::CHaikuJumpFallState()
	:CState(STATE_TYPE::HAIKUJUMPFALLSTATE)
{
}

CHaikuJumpFallState::~CHaikuJumpFallState()
{
}

void CHaikuJumpFallState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"JumpFall");
}

void CHaikuJumpFallState::finaltick()
{
	if (KEY_PRESSED(KEY::LEFT)) // Á¡ÇÁÁß -> ÁÂ,¿ì ÀÌµ¿
	{
		GetOwnerObj()->Movement()->AddForce(Vec3(-170.f, 0.f, 0.f));
	}

	if ((KEY_PRESSED(KEY::RIGHT)))
	{
		GetOwnerObj()->Movement()->AddForce(Vec3(170.f, 0.f, 0.f));
	}

	if ((KEY_PRESSED(KEY::X)))
	{
		ChangeState(L"JumpFallIdleAttack");
	}

	// Á¡ÇÁ°¡ ³¡³¯ ¶§ (JumpFall ÀÌ ³¡³¯ ¶§) == ÇÃ·§Æû ¹Ù´ÚÀ» ¹â°Ô µÇ¾úÀ» ¶§
	if (true == GetOwnerObj()->Movement()->IsGround())
	{
		if ((KEY_PRESSED(KEY::RIGHT)) || (KEY_PRESSED(KEY::LEFT))) // °È´Â Áß
		{
			ChangeState(L"Walk");
		}
		else if ((KEY_NONE(KEY::RIGHT)) || (KEY_NONE(KEY::LEFT)))
		{
			ChangeState(L"Idle");
		}
	}
}

void CHaikuJumpFallState::Exit()
{
}


void CHaikuJumpFallState::SaveToFile(FILE* _File)
{
}

void CHaikuJumpFallState::LoadFromFile(FILE* _File)
{
}