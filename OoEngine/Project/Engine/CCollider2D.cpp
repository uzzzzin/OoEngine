#include "pch.h"
#include "CCollider2D.h"
#include "CCollisionMgr.h"
#include "CTransform.h"
#include "CScript.h"

#include "CTaskMgr.h"

CCollider2D::CCollider2D()
	: CComponent(COMPONENT_TYPE::COLLIDER2D)
	, m_Type(COLLIDER2D_TYPE::RECT)
	, m_bAbsolute(false)
	, m_vOffsetScale(1.f, 1.f, 1.f)
	, m_CollisionCount(0)
	, m_bActive(true)
	, m_bWillDeactive(false)
{
	m_matColWorld = XMMatrixIdentity();
}

CCollider2D::CCollider2D(const CCollider2D& _Other)
	: CComponent(_Other)
	, m_Type(_Other.m_Type)
	, m_CollisionCount(0)
	, m_bAbsolute(_Other.m_bAbsolute)
	, m_vOffsetScale(_Other.m_vOffsetScale)
	, m_vOffsetRotate(_Other.m_vOffsetRotate)
	, m_vOffsetPos(_Other.m_vOffsetPos)
	, m_bActive(_Other.m_bActive)
	, m_bWillDeactive(false)

{
}

CCollider2D::~CCollider2D()
{
}

Vec3 CCollider2D::GetColliderFinalPos()
{
	//Vec3 pFinalPos = GetOwner()->Transform()->GetWorldPos();
	//pFinalPos += m_vOffsetPos;

	//return pFinalPos;

	return m_vFinalPos;
}

Vec3 CCollider2D::GetColliderFinalScale()
{
	Vec3 pRealScale = m_vOffsetScale;
	if (true == m_bAbsolute) // 절대 크기
	{
		return pRealScale;
	}
	else // Owner의 배율 Scale
	{
		pRealScale *= GetOwner()->Transform()->GetWorldScale();
		return pRealScale;
	}
}

void CCollider2D::ActivateCollision()
{
	m_bActive = true; // ON
	//m_bWillDeactive = false; // 비활성화 될 거 예요? -> 아니요
}

void CCollider2D::DeactivateCollision()
{
	//m_bWillDeactive = true; // 비활성화 될 거 예요? -> 네
	// m_bActive = false; // 곧바로 Off 하지 않고 지연 처리

	FTask task = {};
	task.Type = TASK_TYPE::COLLIDER2D_WILL_DEACTIVE;
	task.Param_1 = (DWORD_PTR)this;
	CTaskMgr::GetInst()->AddTask(task);
}

void CCollider2D::BeginOverlap(CCollider2D* _OtherCollider)
{
	++m_CollisionCount;

	const vector<CScript*>& vecScripts = GetOwner()->GetScripts();
	for (size_t i = 0; i < vecScripts.size(); ++i)
	{
		vecScripts[i]->BeginOverlap(this, _OtherCollider->GetOwner(), _OtherCollider);
	}
}

void CCollider2D::Overlap(CCollider2D* _OtherCollider)
{
	const vector<CScript*>& vecScripts = GetOwner()->GetScripts();
	for (size_t i = 0; i < vecScripts.size(); ++i)
	{
		vecScripts[i]->Overlap(this, _OtherCollider->GetOwner(), _OtherCollider);
	}
}

void CCollider2D::EndOverlap(CCollider2D* _OtherCollider)
{
	--m_CollisionCount;

	const vector<CScript*>& vecScripts = GetOwner()->GetScripts();
	for (size_t i = 0; i < vecScripts.size(); ++i)
	{
		vecScripts[i]->EndOverlap(this, _OtherCollider->GetOwner(), _OtherCollider);
	}
}

void CCollider2D::finaltick()
{
	// 비활성화가 예정된 상태면
	if (true == m_bWillDeactive) // Task를 통해 true로 변경됨.
	{
		// 이제 비활성화가 진짜 진행될 거예요 --> task 등록
		FTask task = {};
		task.Type = TASK_TYPE::COLLIDER2D_DEACTIVE;
		task.Param_1 = (DWORD_PTR)this;
		CTaskMgr::GetInst()->AddTask(task);
	}

	if (false == m_bActive) // 충돌체가 활성화 되지 않았다면
		return;

	// 최종 위치 값 계산
	m_vPrevFinalPos = m_vFinalPos;
	m_vFinalPos = GetOwner()->Transform()->GetWorldPos();
	m_vFinalPos += m_vOffsetPos;

	// 충돌체의 로컬 SRT 행렬 계산
	// Owner에서 추가로 적용될 Offset 정보들을 담은 행렬
	m_matColWorld = XMMatrixScaling(m_vOffsetScale.x, m_vOffsetScale.y, m_vOffsetScale.z);
	m_matColWorld *= XMMatrixRotationZ(m_vOffsetRotate.z); // // 2D라 Z축만 Rotation 하도록 설정했어요.
	m_matColWorld *= XMMatrixTranslation(m_vOffsetPos.x, m_vOffsetPos.y, m_vOffsetPos.z);
	//TODO: 3D를 위한 Rotation 기능 추가 -> 아마 Collider3D Component로 만들어질 예정.

	// 충돌체에 적용시킬 GameObject(Owner)의 월드 행렬
	const Matrix& matObjWorld = Transform()->GetWorldMat();

	if (m_bAbsolute) // GameObject 의 Scale 에 영향을 받지 않으려는 경우 --> 배율로 SRT를 적용하지 않겠다는 것
	{
		// GameObject의 Scale이 그대로 적용이 되어버리면 --> SRT 순서에 의해 Rotate, Translate 값들도 바뀌어버린다.
		// true == Absolute 라면 --> 절대적인 Scale을 갖고 그 Scale을 기준으로 Rotate, Translate 값들도 변경되어야 한다.

		// 절대적인 크기를 갖기 위해 원래 GameObject(Owner)의 월드 행렬 중 Scale의 크기를 곱할 때,
		// GameObject의 Scale 행렬의 역행렬을 곱해 단위행렬로 만들어(무효화) Scale을 단위 행렬로 만들어버린다.
		Vec3 vWorldScale = Transform()->GetWorldScale();
		Matrix matScaleInv = XMMatrixScaling(vWorldScale.x, vWorldScale.y, vWorldScale.z);
		matScaleInv = XMMatrixInverse(nullptr, matScaleInv);

		// Collider World Mat * ( GameObject Scale * Scale Inverse * Rotation * Translation )
		// = Collider S * R * T * ( GameObject Identity * Rotation * Translation )
		m_matColWorld = m_matColWorld * matScaleInv * matObjWorld;
	}
	else // GameObject 의 Scale 에 영향을 받는 경우
	{
		m_matColWorld *= matObjWorld;
	}
 
	if(true == CCollisionMgr::GetInst()->IsDebugOption())
	{
		// 충돌중이면 Red, 충돌하고 있지 않으면 Green
		if (0 == m_CollisionCount)
		{
			GamePlayStatic::DrawDebugRect(m_matColWorld, Vec3(0.f, 1.f, 0.f), false);
		}
		else
		{
			GamePlayStatic::DrawDebugRect(m_matColWorld, Vec3(1.f, 0.f, 0.f), false);
		}
	}
}

void CCollider2D::SaveToFile(FILE* _File)
{
	fwrite(&m_vOffsetPos, sizeof(Vec3), 1, _File);
	fwrite(&m_vOffsetScale, sizeof(Vec3), 1, _File);
	fwrite(&m_vOffsetRotate, sizeof(Vec3), 1, _File);
	fwrite(&m_bAbsolute, sizeof(bool), 1, _File);
	fwrite(&m_bActive, sizeof(bool), 1, _File);
	fwrite(&m_bWillDeactive, sizeof(bool), 1, _File);
}

void CCollider2D::LoadFromFile(FILE* _File)
{
	fread(&m_vOffsetPos, sizeof(Vec3), 1, _File);
	fread(&m_vOffsetScale, sizeof(Vec3), 1, _File);
	fread(&m_vOffsetRotate, sizeof(Vec3), 1, _File);
	fread(&m_bAbsolute, sizeof(bool), 1, _File);
	fread(&m_bActive, sizeof(bool), 1, _File);
	fread(&m_bWillDeactive, sizeof(bool), 1, _File);
}
