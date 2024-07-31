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
	transform.vWorldPos = Vec4(m_vRelativePos);
	transform.vWorldScale = Vec4(m_vRelativeScale);

	CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::TRANSFORM);
	pCB->SetData(&transform); // transform 정보 CB로 보냄.
	pCB->UpdateData(0); // B0 레지스터 바인딩.
}

void CTransform::finaltick()
{
	UpdateData();
}

