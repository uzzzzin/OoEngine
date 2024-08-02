#include "pch.h"
#include "CTransform.h"

#include "CDevice.h"
#include "CConstBuffer.h"

CTransform::CTransform()
	: CComponent(COMPONENT_TYPE::TRANSFORM)
	, m_vRelativeScale(Vec3(1.f, 1.f, 1.f))
{
}

CTransform::~CTransform()
{
}

void CTransform::UpdateData()
{
	tTransformConstBuffer transform = {};
	transform.matWorld = m_matWorld;

	CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::TRANSFORM);
	pCB->SetData(&transform); // transform 정보 CB로 보냄.
	pCB->UpdateData(0); // B0 레지스터 바인딩.
}

void CTransform::finaltick()
{
	m_matWorld = XMMatrixIdentity();

	m_matWorld._11 = m_vRelativeScale.x;
	m_matWorld._22 = m_vRelativeScale.y;
	m_matWorld._33 = m_vRelativeScale.z;

	m_matWorld._41 = m_vRelativePos.x;
	m_matWorld._42 = m_vRelativePos.y;
	m_matWorld._43 = m_vRelativePos.z;

}

