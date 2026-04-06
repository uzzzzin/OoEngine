#include "pch.h"
#include "CHaikuIdleAttackState.h"

#include <Engine/CTimeMgr.h>
#include <Engine/CKeyMgr.h>
#include <Engine/CTransform.h>
#include <Engine/CAnimator2D.h>
#include <Engine/CAnim.h>

#include <Scripts/CHaikuScript.h>

CHaikuIdleAttackState::CHaikuIdleAttackState()
	: CState(STATE_TYPE::HAIKUIDLEATTACKSTATE)
	, m_AttackAnimIdx(0)
	, duration(0)
	, accTime(0)
{
}

CHaikuIdleAttackState::~CHaikuIdleAttackState()
{
}

void CHaikuIdleAttackState::Enter()
{
	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(true); // 공격 상태 진입

	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(112.f, 128.f, 1.f)); // 애님 위한 크기 임시 변경
	switch (m_AttackAnimIdx)
	{
	case 0: 
	{
		GetOwnerObj()->Animator2D()->Play(L"IdleAttack1", false);
	}
	break;

	case 1: 
	{
		GetOwnerObj()->Animator2D()->Play(L"IdleAttack2", false);
	}
	break;

	case 2: 
	{
		GetOwnerObj()->Animator2D()->Play(L"IdleAttack3", false);
	}
	break;
	}

	// 해당 애님의 총 Duration을 가져옴
	vector<tAnimFrm> frms = GetOwnerObj()->Animator2D()->GetCurAnim()->GetVecFrm();
	for (int i = 0; i < frms.size(); ++i)
	{
		duration += frms[i].Duration;
	}

	//TODO 자식 Sword 로직 추가해야 함
}

void CHaikuIdleAttackState::finaltick()
{
	if (duration >= accTime)
	{
		accTime += DT;
	}
	else
	{
		ChangeState(L"AttackEnd");
	}

	// 공격중인데 걷고 있어용.. 좌, 우 걷기
	if (KEY_PRESSED(KEY::LEFT) && KEY_NONE(KEY::RIGHT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(-400.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::RIGHT) && KEY_NONE(KEY::LEFT) && GetOwnerObj()->Movement()->IsGround())
	{
		GetOwnerObj()->Movement()->SetVelocity(Vec3(400.f, 0.f, 0.f));
	}
}

void CHaikuIdleAttackState::Exit()
{
	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(80.f, 64.f, 1.f)); // Attack이 끝났으니 원래 크기로 되돌리기

	AddAttackAnimIdx(); // 다음 Attack Anim으로 미리 준비
	duration = 0;
	accTime = 0;

	//TODO 이건 HaikuAttackEndState에서 할게요
	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(false); // 공격 상태 빠져나감
}

void CHaikuIdleAttackState::AddAttackAnimIdx()
{
	if (2 <= m_AttackAnimIdx)
	{
		m_AttackAnimIdx = 0;
	}
	else
	{
		m_AttackAnimIdx += 1;
	}
}