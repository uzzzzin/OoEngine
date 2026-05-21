#include "pch.h"
#include "CHaikuWalkState.h"

#include <Engine/CGameObject.h>
#include <Engine/CAnimator2D.h>
#include <Engine/CKeyMgr.h>
#include <Engine/CMovement.h>

CHaikuWalkState::CHaikuWalkState()
	: CState(HAIKUWALKSTATE)
{
}

CHaikuWalkState::~CHaikuWalkState()
{
}

void CHaikuWalkState::Enter()
{
	GetOwnerObj()->Animator2D()->Play(L"Walk", true);
}

void CHaikuWalkState::Exit()
{
}

void CHaikuWalkState::finaltick()
{
	// ÇÃ·§Æû ³ôÀÌ Â÷ÀÌ·Î ¶³¾îÁö´Â ÁßÀÏ ¶§
	if (false == GetOwnerObj()->Movement()->IsGround())
	{
		ChangeState(L"JumpFall");
	}

	// ´ë½¬
	if (KEY_TAP(KEY::C))
	{
		ChangeState(L"Dash");
	}

	// ÀÏ¹Ý °ø°Ý
	if (KEY_TAP(KEY::X))
	{
		ChangeState(L"IdleAttack");
	}

	// ÁÂ, ¿ì °È±â
	if (KEY_PRESSED(KEY::LEFT) && KEY_NONE(KEY::RIGHT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-400.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::RIGHT) && KEY_NONE(KEY::LEFT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(400.f, 0.f, 0.f));
	}

	// °È´Â °É ¸ØÃß¸é State º¯°æ
	if (KEY_RELEASED(KEY::LEFT))
	{
		if (KEY_NONE(KEY::RIGHT))
		{
			GetOwnerObj()->Movement()->SetVelocity(Vec3());
			ChangeState(L"Idle");
		}
	}

	if (KEY_RELEASED(KEY::RIGHT))
	{
		if (KEY_NONE(KEY::LEFT))
		{
			GetOwnerObj()->Movement()->SetVelocity(Vec3());
			ChangeState(L"Idle");
		}
	}

	// Á¡ÇÁ
	if (KEY_TAP(KEY::SPACE)) // || KEY_PRESSED(KEY::SPACE)
	{
		ChangeState(L"JumpRise");
	}
}

void CHaikuWalkState::SaveToFile(FILE* _File)
{
}

void CHaikuWalkState::LoadFromFile(FILE* _File)
{
}