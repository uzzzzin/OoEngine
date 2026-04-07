#include "pch.h"
#include "CHaikuSwordScript.h"

#include "CHaikuScript.h"

#include <Engine/CCollider2D.h>

CHaikuSwordScript::CHaikuSwordScript()
	: CScript(SCRIPT_TYPE::HAIKUSWORDSCRIPT)
{
}

CHaikuSwordScript::~CHaikuSwordScript()
{
}

void CHaikuSwordScript::PlayAttackAnim(wstring _haikuAnim, bool _bRepeat)
{
	Animator2D()->Play(_haikuAnim, _bRepeat);
}

void CHaikuSwordScript::PlayIdleAnim()
{
	Animator2D()->Play(L"Idle", false);
}

void CHaikuSwordScript::begin()
{
	Animator2D()->Play(L"Idle", false);
	Collider2D()->DeactivateCollision();
}

void CHaikuSwordScript::tick()
{
	// Haiku의 방향을 가져와서 적용
	int dir = GetOwner()->GetParent()->GetScript<CHaikuScript>()->GetCurWalkDir();
	GetRenderComponent()->GetDynamicMaterial()->SetScalarParam(SCALAR_PARAM::INT_3, dir);

	// Collider의 방향 별로 offset을 조정
	if (1 == dir) // 오른쪽
		Collider2D()->SetOffsetPos(Vec2(0.06, -0.005));
	else if (2 == dir) // 왼쪽
		Collider2D()->SetOffsetPos(Vec2(-0.06, -0.005));

}