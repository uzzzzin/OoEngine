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

	// ¸ØÃã °ø°Ý
	if (KEY_TAP(KEY::X))
	{
		ChangeState(L"IdleAttack");
	}

	// ÁÂ, ¿ì °È±â
	if (KEY_NONE(KEY::SPACE) && (KEY_TAP(KEY::LEFT) || KEY_TAP(KEY::RIGHT) || KEY_PRESSED(KEY::LEFT) || KEY_PRESSED(KEY::RIGHT)))
	{
		ChangeState(L"Walk");
	}

	// Á¡ÇÁ
	if (KEY_TAP(KEY::SPACE) || KEY_PRESSED(KEY::SPACE))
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