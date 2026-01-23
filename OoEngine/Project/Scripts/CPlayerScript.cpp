#include "pch.h"
#include "CPlayerScript.h"

#include <Engine/CAssetMgr.h>
#include <Engine/CStructuredBuffer.h>


#include "CMissileScript.h"

//! Test Script

CPlayerScript::CPlayerScript()
	: CScript(SCRIPT_TYPE::PLAYERSCRIPT)
	, m_Speed(400.f)
	, target(nullptr)
{
}

CPlayerScript::~CPlayerScript()
{
	//if (nullptr != testBuffer)
	//	delete testBuffer;
}

void CPlayerScript::begin()
{
	// 시작 시 사용할 프리펩 지정
	//m_ParticlePrefab = CAssetMgr::GetInst()->FindAsset<CPrefab>(L"ParticlePrefab");
	//m_MissilePrefab = CAssetMgr::GetInst()->FindAsset<CPrefab>(L"MissilePrefab");
	m_MissilePrefab = CAssetMgr::GetInst()->FindAsset<CPrefab>(L"prefab\\missile.pref");

	// (UI) Script Property 지정
	m_TestTexture = CAssetMgr::GetInst()->FindAsset<CTexture>(L"texture\\bubble.png");
	AddScriptProperty(PROPERTY_TYPE::FLOAT, "Player Speed", &m_Speed);
	AddScriptProperty(PROPERTY_TYPE::VEC3, "Test Parameter", &m_TestParameter);
	AddScriptProperty(PROPERTY_TYPE::TEXTURE, "Test Texture", &m_TestTexture);

	if (nullptr != StateMachine()->GetFSM())
	{
		StateMachine()->GetDynamicFSM()->ChangeState(L"test0");
	}
}

void CPlayerScript::tick()
{
	// ChangeState Test
	if (KEY_RELEASED(KEY::T))
	{
		if (L"test0" == StateMachine()->GetDynamicFSM()->GetCurStateKey())
		{
			StateMachine()->GetDynamicFSM()->ChangeState(L"test1");
			Animator2D()->Play(L"tt", true);
			CAnim* pAnim = Animator2D()->FindAnim(L"tt");
			int a = 0;
		}

		if (L"test1" == StateMachine()->GetDynamicFSM()->GetCurStateKey())
		{
			StateMachine()->GetDynamicFSM()->ChangeState(L"test0");
			Animator2D()->Play(L"TEST", true);
		}
	}

	if (KEY_TAP(KEY::Q))
	{
		GetRenderComponent()->GetDynamicMaterial()->SetScalarParam(SCALAR_PARAM::INT_0, 1);
	}
	else if (KEY_RELEASED(KEY::Q))
	{
		GetRenderComponent()->RevertToSharedMaterial();
	}

	Vec3 vPos = Transform()->GetRelativePos();
	Vec3 vRot = Transform()->GetRelativeRotation();

	if (KEY_PRESSED(KEY::UP))
	{
		//if(false == Movement()->IsGround())
			Movement()->SetVelocity(Vec3(0.f, 200.f, 0.f));
		//vPos.y += DT * m_Speed;
	}

	if (KEY_PRESSED(KEY::DOWN))
	{
		//if (false == Movement()->IsGround())
			Movement()->SetVelocity(Vec3(0.f, -200.f, 0.f));
		//vPos.y -= DT * m_Speed;
	}

	if (KEY_PRESSED(KEY::LEFT))
	{
		//vPos.x -= DT * m_Speed;
		Movement()->SetVelocity(Vec3(-200.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::RIGHT))
	{
		//vPos.x += DT * m_Speed;
		Movement()->SetVelocity(Vec3(200.f, 0.f, 0.f));
	}

	if (KEY_PRESSED(KEY::X))
	{
		vRot.x += DT * XM_PI;
	}

	if (KEY_PRESSED(KEY::Y))
	{
		vRot.y += DT * XM_PI;
	}

	if (KEY_PRESSED(KEY::Z))
	{
		vRot.z += DT * XM_PI;
	}

	Transform()->SetRelativePos(vPos);
	Transform()->SetRelativeRotation(vRot);

	if (KEY_TAP(KEY::SPACE))
	{
		Instantiate(m_MissilePrefab, 0, Transform()->GetRelativePos());
		//Instantiate(m_ParticlePrefab, 0, Transform()->GetRelativePos());
	}

	if (KEY_TAP(KEY::L))
	{
		if (true == Collider2D()->IsActive())
		{
			Collider2D()->DeactivateCollision();
		}
		else
		{
			Collider2D()->ActivateCollision();
		}
	}
}

void CPlayerScript::BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
	//_OtherObj->Destory();

	//Collider2D()->DeactivateCollision();
	//m_Speed = 0.f;
}

void CPlayerScript::Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CPlayerScript::EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CPlayerScript::SaveToFile(FILE* _File)
{
	fwrite(&m_Speed, sizeof(float), 1, _File);
	//SaveAssetRef(m_ParticlePrefab, _File);
	SaveAssetRef(m_MissilePrefab, _File);
}

void CPlayerScript::LoadFromFile(FILE* _File)
{
	//!? Script Test
	fread(&m_Speed, sizeof(float), 1, _File);
	//LoadAssetRef(m_ParticlePrefab, _File);
	LoadAssetRef(m_MissilePrefab, _File);
}