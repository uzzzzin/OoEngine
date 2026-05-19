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
	
	if(true == GetOwnerObj()->Movement()->IsGround()) // platform에 있는 상태일 때
		GetOwnerObj()->Animator2D()->Play(L"AttackEnd");
	else
	{
		// OnGround 상태가 아닐 뗴 == 점프 상태일 때
		ChangeState(L"JumpFall"); // 점프 상태에서는 AttackEnd 상태로는 명시적으로 들어오지만, 바로 JumpFall 상태로 빠져나가긴 합니다
		//TODO JumpRiseAttackState의 탈출 조건이 JumpFallAttackState와 다를 땐 
		//TODO 1. 분기처리가 더욱히 필요합니다.
		//TODO 2. 각 JumpAttack State에서 바로 ChangeState()를 하고, AttackEnd 될 때 수행되어야 하는 행동들도 추가해줘야 함.
	}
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