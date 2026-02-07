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
	if (KEY_PRESSED(KEY::LEFT) && KEY_NONE(KEY::RIGHT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-400.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::RIGHT) && KEY_NONE(KEY::LEFT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(400.f, 0.f, 0.f));
	}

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
}

void CHaikuWalkState::SaveToFile(FILE* _File)
{
}

void CHaikuWalkState::LoadFromFile(FILE* _File)
{
}