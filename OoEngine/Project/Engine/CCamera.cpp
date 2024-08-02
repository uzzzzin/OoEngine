#include "pch.h"
#include "CCamera.h"

#include "CTransform.h"
CCamera::CCamera()
	: CComponent(COMPONENT_TYPE::CAMERA)
	, m_FOV(0.f)
	, m_Width(0.f)
	, m_Scale(0.f)
	, m_AspectRatio(1.f)
	, m_Far(10000.f)
{
}

CCamera::~CCamera()
{
}


void CCamera::finaltick()
{
}