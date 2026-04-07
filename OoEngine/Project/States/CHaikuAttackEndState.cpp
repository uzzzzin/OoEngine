#include "pch.h"
#include "CHaikuAttackEndState.h"

#include <Engine/CTimeMgr.h>
#include <Engine/CKeyMgr.h>
#include <Engine/CTransform.h>
#include <Engine/CAnimator2D.h>

#include <Scripts/CHaikuSwordScript.h>

CHaikuAttackEndState::CHaikuAttackEndState()
	: CState(STATE_TYPE::HAIKUATTACKENDSTATE)
	, duration(0.2)
	, accTime(0)
{
}

CHaikuAttackEndState::~CHaikuAttackEndState()
{
}

void CHaikuAttackEndState::Enter()
{
	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(112.f, 128.f, 1.f)); // 애님 위한 크기 임시 변경
	GetOwnerObj()->Animator2D()->Play(L"AttackEnd");
}

void CHaikuAttackEndState::finaltick()
{
	if (duration >= accTime)
	{
		accTime += DT;
	}
	else
	{
		// EndState가 끝났을 때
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

void CHaikuAttackEndState::Exit()
{
	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(80.f, 64.f, 1.f)); // AttackEnd State가 끝났으니 원래 크기로 되돌리기
	accTime = 0;
	
	// Sword 애니메이션을 꺼줌
	vector<CGameObject*> pChild = GetOwnerObj()->GetChildren();
	for (int i = 0; i < pChild.size(); ++i)
	{
		pChild[i]->GetScript<CHaikuSwordScript>()->PlayIdleAnim();
	}

	// Sword의 Collider를 비활성화
	pChild[0]->Collider2D()->DeactivateCollision();
}