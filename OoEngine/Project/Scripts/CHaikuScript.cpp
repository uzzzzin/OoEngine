#include "pch.h"
#include "CHaikuScript.h"
#include "CPlatformScript.h"

#include "CHaikuSwordScript.h"

CHaikuScript::CHaikuScript()
	: CScript(SCRIPT_TYPE::HAIKUSCRIPT)
	, m_OverlapGroundCount(0)
	, m_curWalkDir(0)
	, m_bAttacking(false)
{
}

CHaikuScript::~CHaikuScript()
{
}

void CHaikuScript::begin()
{
	StateMachine()->GetDynamicFSM()->ChangeState(L"Idle");
}

void CHaikuScript::tick()
{
	if(false == m_bAttacking) // 공격 중이 아닐 때만..
	{
		if (KEY_TAP(KEY::LEFT))
		{
			m_curWalkDir = 2; // 현재 왼쪽

			if (KEY_NONE(KEY::SPACE)) // 점프중일 때 Walk상태로 변하면 안 됨
				StateMachine()->GetDynamicFSM()->ChangeState(L"Walk");
		}

		if (KEY_TAP(KEY::RIGHT))
		{
			m_curWalkDir = 1; // 현재 오른쪽

			if (KEY_NONE(KEY::SPACE)) // 점프중일 때 Walk상태로 변하면 안 됨
				StateMachine()->GetDynamicFSM()->ChangeState(L"Walk");
		}

		GetRenderComponent()->GetDynamicMaterial()->SetScalarParam(SCALAR_PARAM::INT_3, m_curWalkDir);
	}
}

void CHaikuScript::BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CHaikuScript::Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CHaikuScript::EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CHaikuScript::SaveToFile(FILE* _File)
{
}

void CHaikuScript::LoadFromFile(FILE* _File)
{
}

void CHaikuScript::AddOverlapGround(CGameObject* _pObejct)
{
	m_vecGrounds.push_back(_pObejct);
	m_OverlapGroundCount = m_vecGrounds.size();
}

void CHaikuScript::SubOverlapGround(CGameObject* _pObejct)
{
	vector<CGameObject*>::iterator iter = m_vecGrounds.begin();

	for (; iter != m_vecGrounds.end();)
	{
		if (*iter == _pObejct)
		{
			iter = m_vecGrounds.erase(iter);
		}
		else
		{
			++iter;
		}
	}

	m_OverlapGroundCount = m_vecGrounds.size();
}