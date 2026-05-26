#include "pch.h"
#include "CHaikuJumpRiseIdleAttackState.h"

#include <Engine/CAnim.h>
#include <Scripts/CHaikuScript.h>

CHaikuJumpRiseIdleAttackState::CHaikuJumpRiseIdleAttackState()
	: CState(STATE_TYPE::HAIKUJUMPRISEIDLEATTACKSTATE)
	, m_accTime(0.f)
	, m_duration(0.f)
	, m_jumpAccel(200.f)
{
}

CHaikuJumpRiseIdleAttackState::~CHaikuJumpRiseIdleAttackState()
{
}

void CHaikuJumpRiseIdleAttackState::Enter()
{
	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(true);

	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(112.f, 128.f, 1.f)); // 애님 위한 크기 임시 변경

	// Enter
	// Haiku -> Anim Play
	// Haiku Sword -> Anim Play
	// Haiku Sword -> Collider Activate

	GetOwnerObj()->Animator2D()->Play(L"JumpRIseIdleAttack", false);
	vector<CGameObject*> pChild = GetOwnerObj()->GetChildren(); // Child는 Haiku의 Sword 하나밖에 없음
	if (1 != pChild.size()) assert(nullptr); //TODO 나중에 Particle 생겨서 Child 늘어나면 바꿔줘야 함. FindGO로 가는 게 나으려나
	pChild[0]->Animator2D()->Play(L"IdleAttack1", false); // Sword 애님 플레이
	pChild[0]->Collider2D()->ActivateCollision(); // Sword Collider 활성화

	vector<tAnimFrm> frms = GetOwnerObj()->Animator2D()->GetCurAnim()->GetVecFrm();
	for (int i = 0; i < frms.size(); ++i)
	{
		m_duration += frms[i].Duration; // Haiku 애님의 총 Duration을 가져와서 멤버 변수로 들고 있음
	}
}

void CHaikuJumpRiseIdleAttackState::finaltick()
{
	m_accTime += DT;

	if (m_accTime > m_duration)
	{
		ChangeState(L"AttackEnd"); // Haiku Animatior Play가 끝나면 해당 State도 끝납니다
	}

	if (KEY_PRESSED(KEY::SPACE)) // 점프중이에요
	{
		Vec3 vVelo = GetOwnerObj()->Movement()->GetVelocity();

		// 점프중 -> 위로 올려줌
		GetOwnerObj()->Movement()->SetVelocity(Vec3(vVelo.x, vVelo.y + m_jumpAccel * DT, vVelo.z));

		// 점프중 -> 좌,우 이동
		if (KEY_PRESSED(KEY::LEFT))
		{
			GetOwnerObj()->Movement()->AddForce(Vec3(-80.f, 10.f, 0.f));
		}

		if (KEY_PRESSED(KEY::RIGHT))
		{
			GetOwnerObj()->Movement()->AddForce(Vec3(80.f, 10.f, 0.f));
		}
	}
}

void CHaikuJumpRiseIdleAttackState::Exit()
{
	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(80.f, 64.f, 1.f)); // Attack이 끝났으니 원래 크기로 되돌리기

	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(false); // 공격 상태 빠져나감
}