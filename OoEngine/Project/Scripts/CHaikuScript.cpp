#include "pch.h"
#include "CHaikuScript.h"
#include "CPlatformScript.h"

CHaikuScript::CHaikuScript()
	: CScript(SCRIPT_TYPE::HAIKUSCRIPT)
	, m_speed(30.f)
	, m_OverlapGroundCount(0)
{
}

CHaikuScript::~CHaikuScript()
{
}

void CHaikuScript::begin()
{
}

void CHaikuScript::tick()
{
	Vec3 vVelocity = Movement()->GetVelocity();
	if (KEY_PRESSED(KEY::UP))
	{
		vVelocity.y += m_speed;
		//Movement()->SetVelocity(Vec3(0.f, 200.f, 0.f));
	}

	if (KEY_PRESSED(KEY::DOWN))
	{
		vVelocity.y -= m_speed;
		//Movement()->SetVelocity(Vec3(0.f, -200.f, 0.f));
	}

	if (KEY_PRESSED(KEY::LEFT))
	{
		vVelocity.x -= m_speed;
		//Movement()->SetVelocity(Vec3(-200.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::RIGHT))
	{
		vVelocity.x += m_speed;
		//Movement()->SetVelocity(Vec3(200.f, 0.f, 0.f));
	}
	Movement()->SetVelocity(vVelocity);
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