#include "pch.h"
#include "CHaikuJumpFallIdleAttackState.h"

#include <Engine/CAnim.h>
#include <Scripts/CHaikuScript.h>

CHaikuJumpFallIdleAttackState::CHaikuJumpFallIdleAttackState()
	: CState(STATE_TYPE::HAIKUJUMPFALLIDLEATTACKSTATE)
	, m_accTime(0.f)
	, m_duration(0.f)
{
}

CHaikuJumpFallIdleAttackState::~CHaikuJumpFallIdleAttackState()
{
}

void CHaikuJumpFallIdleAttackState::Enter()
{
	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(true); // 공격 상태 진입

	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(112.f, 128.f, 1.f)); // 애님 위한 크기 임시 변경

	// <Enter>
	// - Haiku -> Anim Play
	// - Haiku Sword -> Anim Play
	// - Haiku Sword -> Collider Activate

	GetOwnerObj()->Animator2D()->Play(L"JumpFallIdleAttack", false);
	vector<CGameObject*> pChild = GetOwnerObj()->GetChildren(); // Child는 Haiku의 Sword 하나밖에 없음
	if (1 != pChild.size()) assert(nullptr); //TODO 나중에 Particle 생겨서 Child 늘어나면 바꿔줘야 함. FindGO로 가는 게 나으려나
	pChild[0]->Animator2D()->Play(L"IdleAttack2", false); // Sword 애님 플레이
	pChild[0]->Collider2D()->ActivateCollision(); // Sword Collider 활성화

	vector<tAnimFrm> frms = GetOwnerObj()->Animator2D()->GetCurAnim()->GetVecFrm();
	for (int i = 0; i < frms.size(); ++i)
	{
		m_duration += frms[i].Duration; // Haiku 애님의 총 Duration을 가져와서 멤버 변수로 들고 있음
	}
}

void CHaikuJumpFallIdleAttackState::finaltick()
{
	// - Haiku, Haiku Sword Anim Play End -> JumpFall

	m_accTime += DT;

	if (m_accTime > m_duration)
	{
		ChangeState(L"AttackEnd");
	}

	if (KEY_PRESSED(KEY::LEFT)) // JumpAttack중이니까 -> 좌,우 이동은 조금씩만 할 수 있게
	{
		GetOwnerObj()->Movement()->AddForce(Vec3(-100.f, 0.f, 0.f)); // def 100
	}

	if ((KEY_PRESSED(KEY::RIGHT)))
	{
		GetOwnerObj()->Movement()->AddForce(Vec3(100.f, 0.f, 0.f));
	}
}

void CHaikuJumpFallIdleAttackState::Exit()
{
	GetOwnerObj()->Transform()->SetRelativeScale(Vec3(80.f, 64.f, 1.f)); // Attack이 끝났으니 원래 크기로 되돌리기

	CHaikuScript* pScpt = GetOwnerObj()->GetScript<CHaikuScript>();
	pScpt->SetAttacking(false); // 공격 상태 빠져나감
}