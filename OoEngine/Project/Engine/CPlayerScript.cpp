#include "pch.h"
#include "CPlayerScript.h"

#include "CAssetMgr.h"

#include "CMissileScript.h"

#include "CStructuredBuffer.h"

//! Test Script

CPlayerScript::CPlayerScript()
	: m_Speed(400.f)
	, target(nullptr)
	//, testBuffer(nullptr)
{
}

CPlayerScript::~CPlayerScript()
{
	//if (nullptr != testBuffer)
	//	delete testBuffer;
}

void CPlayerScript::begin()
{
	/*Vec4 test = Vec4(1.f, 0.f, 0.f, 1.f);

	testBuffer = new CStructuredBuffer;

	testBuffer->Create(sizeof(Vec4), 1, SB_TYPE::READ_ONLY, true, &test);
	testBuffer->UpdateData(14);*/
}

void CPlayerScript::tick()
{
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
		vPos.y += DT * m_Speed;
	}

	if (KEY_PRESSED(KEY::DOWN))
	{
		vPos.y -= DT * m_Speed;
	}

	if (KEY_PRESSED(KEY::LEFT))
	{
		vPos.x -= DT * m_Speed;
	}

	if (KEY_PRESSED(KEY::RIGHT))
	{
		vPos.x += DT * m_Speed;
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
		// GameObject »ý¼º
		CGameObject* pObj = nullptr;

		pObj = new CGameObject;
		pObj->SetName(L"Missile");
		pObj->AddComponent(new CTransform);
		pObj->AddComponent(new CMeshRender);
		pObj->AddComponent(new CMissileScript);

		pObj->Transform()->SetRelativePos(Transform()->GetRelativePos());
		pObj->Transform()->SetRelativeScale(Vec3(50.f, 50.f, 1.f));

		pObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
		pObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DAlphaBlendMtrl"));

		Ptr<CTexture> pTex = CAssetMgr::GetInst()->Load<CTexture>(L"missile", L"texture\\bubble.png");
		pObj->MeshRender()->GetMaterial()->SetTexParam(TEX_0, pTex);

		GamePlayStatic::SpawnGameObject(pObj, 0);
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

