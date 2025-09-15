#include "pch.h"
#include "CTransform.h"

#include "CDevice.h"
#include "CConstBuffer.h"

CTransform::CTransform()
	: CComponent(COMPONENT_TYPE::TRANSFORM)
	, m_vRelativeScale(Vec3(1.f, 1.f, 1.f))
	, m_bAbsolute(true)
{
}

CTransform::~CTransform()
{
}

void CTransform::finaltick()
{
	m_matWorld = XMMatrixIdentity();

	// Scale
	Matrix matScale = XMMatrixScaling(m_vRelativeScale.x, m_vRelativeScale.y, m_vRelativeScale.z);
	
	// Rotation
	Matrix matRotX = XMMatrixRotationX(m_vRelativeRotation.x);
	Matrix matRotY = XMMatrixRotationY(m_vRelativeRotation.y);
	Matrix matRotZ = XMMatrixRotationZ(m_vRelativeRotation.z);

	// Traslation
	Matrix matTranslation = XMMatrixTranslation(m_vRelativePos.x, m_vRelativePos.y, m_vRelativePos.z);
	
	// S -> R -> T
	m_matWorld = matScale * matRotX * matRotY * matRotZ * matTranslation;

	//! 물체의 방향정보 계산하기
	// 물체 고유의 회전 방향 정보(Local, Relative)를 World 기준으로 변환하는 과정
	//! == Relative(Local) -> World

	// 물체의 방향값 다시 계산하기 위해 초기화.
	m_arrWorldDir[(UINT)DIR_TYPE::RIGHT] = m_arrRelativeDir[(UINT)DIR_TYPE::RIGHT] = Vec3(1.f, 0.f, 0.f); // 기본 축 값
	m_arrWorldDir[(UINT)DIR_TYPE::UP]	 = m_arrRelativeDir[(UINT)DIR_TYPE::UP]	   = Vec3(0.f, 1.f, 0.f);
	m_arrWorldDir[(UINT)DIR_TYPE::FRONT] = m_arrRelativeDir[(UINT)DIR_TYPE::FRONT] = Vec3(0.f, 0.f, 1.f);

	for (int i = 0; i < 3; ++i)
	{
		// Relative(월드가 될) 방향을 담은 행렬.
		m_arrRelativeDir[i] = XMVector3TransformNormal(m_arrRelativeDir[i], m_matWorld);
		m_arrRelativeDir[i].Normalize();
	}

	// 부모 GO가 있다면
	if (GetOwner()->GetParent())
	{
		const Matrix& matParentWorld = GetOwner()->GetParent()->Transform()->GetWorldMat();

		if (m_bAbsolute) // 부모 Scale 영향 X
		{
			//Vec3 vParentScale = GetOwner()->GetParent()->Transform()->GetRelativeScale();
			Vec3 vParentScale = GetOwner()->GetParent()->Transform()->GetWorldScale();
			Matrix matParentScaleInv = XMMatrixScaling(1.f / vParentScale.x, 1.f / vParentScale.y, 1.f / vParentScale.z); // Scaling의 Inv는 이렇게 구한다..
			
			// 부모 world에 Scale만 제외하고(T,R) world에 적용함.
			m_matWorld = m_matWorld * matParentScaleInv * matParentWorld; 
		}
		else // 부모 Scale 영향 O
		{
			m_matWorld *= matParentWorld;
		}

		// 방향 정보 저장
		for (int i = 0; i < 3; ++i)
		{
			// m_matWorld 행렬에 크기정보가 있을 수 있으니까, 다시 길이를 1로 정규화 시킴.
			m_arrWorldDir[i] = XMVector3TransformNormal(m_arrWorldDir[i], m_matWorld);
			m_arrWorldDir[i].Normalize();
		}
	}
	else // 부모 GO가 없다면
	{
		for (int i = 0; i < 3; ++i)
		{
			m_arrWorldDir[i] = m_arrRelativeDir[i]; // 구해둔 Relative Dir이 World Dir
		}
	}

	// PrevPos 저장
	m_vPrevWorldPos = m_vCurWorldPos;
	m_vCurWorldPos = GetWorldPos();
}

Vec3 CTransform::GetWorldScale()
{
	CGameObject* pObject = GetOwner();
	Vec3 vWorldScale = Vec3(1.f, 1.f, 1.f);

	while (pObject)
	{
		vWorldScale *= pObject->Transform()->GetRelativeScale(); // GO의 크기 -> Absolute T: 절대, F: 상대

		if (true == pObject->Transform()->IsAbsolute()) 
			break;

		pObject = pObject->GetParent();
	}

	return vWorldScale;
	//CGameObject* pParent = GetOwner()->GetParent();
	//Vec3 vScale = m_vRelativeScale;

	//while (pParent)
	//{
	//	if (!m_bAbsolute) // 부모의 Scale에 영향을 받을 때
	//	{
	//		vScale *= pParent->Transform()->GetRelativeScale();
	//		pParent = pParent->GetParent();
	//	}
	//	else // 부모의 Scale 영향을 받지 않을 때
	//	{
	//		break;
	//	}
	//}

	//return vScale;
}

Vec3 CTransform::GetWorldRot()
{
	return Vec3();
}

void CTransform::UpdateData()
{
	g_Transform.matWorld = m_matWorld;
	g_Transform.matWV = g_Transform.matWorld * g_Transform.matView; // 본인의 월드 * 카메라 기준의 뷰
	g_Transform.matWVP = g_Transform.matWV * g_Transform.matProj; // 본인의 뷰 * 카메라 기준의 투영

	CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::TRANSFORM);
	pCB->SetData(&g_Transform);
	pCB->UpdateData(); // B0 레지스터 바인딩.
}

void CTransform::SaveToFile(FILE* _File)
{
	fwrite(&m_vRelativePos, sizeof(Vec3), 1, _File);
	fwrite(&m_vRelativeScale, sizeof(Vec3), 1, _File);
	fwrite(&m_vRelativeRotation, sizeof(Vec3), 1, _File);
	fwrite(&m_bAbsolute, sizeof(bool), 1, _File);
}

void CTransform::LoadFromFile(FILE* _File)
{
	fread(&m_vRelativePos, sizeof(Vec3), 1, _File);
	fread(&m_vRelativeScale, sizeof(Vec3), 1, _File);
	fread(&m_vRelativeRotation, sizeof(Vec3), 1, _File);
	fread(&m_bAbsolute, sizeof(bool), 1, _File);
}