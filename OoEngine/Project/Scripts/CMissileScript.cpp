#include "pch.h"
#include "CMissileScript.h"
#include <Engine/CAssetMgr.h>
//! Test Script

CMissileScript::CMissileScript()
	: CScript(SCRIPT_TYPE::MISSILESCRIPT)
	, m_Speed(500.f)
	, m_accTime(0.f)
	, m_time(1.f)
{
}

CMissileScript::~CMissileScript()
{
}

void CMissileScript::tick()
{
	Vec3 vPos = Transform()->GetRelativePos();

	vPos.y += m_Speed * DT;

	Transform()->SetRelativePos(vPos);

	if (m_accTime > m_time)
	{
		GetOwner()->Destroy();
	}
	else
	{
		m_accTime += DT;
	}
}

void CMissileScript::begin()
{
	GetRenderComponent()->GetDynamicMaterial()->SetTexParam(TEX_0, CAssetMgr::GetInst()->Load<CTexture>(L"texture\\bubble.png", L"texture\\bubble.png"));
}

void CMissileScript::SaveToFile(FILE* _File)
{

}

void CMissileScript::LoadFromFile(FILE* _File)
{

}