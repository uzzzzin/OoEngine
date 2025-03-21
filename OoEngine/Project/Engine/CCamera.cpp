#include "pch.h"
#include "CCamera.h"

#include "CDevice.h"

#include "CRenderMgr.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CLayer.h"

#include "CGameObject.h"
#include "CTransform.h"

CCamera::CCamera()
	: CComponent(COMPONENT_TYPE::CAMERA)
	, m_CameraPriority(-1) // -1이면 RenderManager에 등록되어 있지 않았다는 것.
	, m_ProjType(PROJ_TYPE::PERSPECTIVE)
	, m_FOV(XM_PI / 2.f)
	, m_Width(0.f)
	, m_Scale(1.f)
	, m_AspectRatio(1.f)
	, m_Far(10000.f)
	, m_Near(1.f)
	, m_bLayerRenderActive(0)
{
	Vec2 vResol = CDevice::GetInst()->GetRenderResolution();
	m_AspectRatio = vResol.x / vResol.y;
}

CCamera::~CCamera()
{
}

void CCamera::finaltick()
{
	//! // 카메라 view 행렬 계산
	// 카메라를 원점으로 이동시킴 -> 이동 행렬
	Vec3 vCamPos = Transform()->GetRelativePos();
	Matrix matTrans = XMMatrixTranslation(-vCamPos.x, -vCamPos.y, -vCamPos.z);

	// 카메라가 보는 방향과 카메라가 향할 방향(기저축)을 일치시켜주기 위함.
	Vec3 vRight = Transform()->GetWorldDir(DIR_TYPE::RIGHT);
	Vec3 vUp = Transform()->GetWorldDir(DIR_TYPE::UP);
	Vec3 vFront = Transform()->GetWorldDir(DIR_TYPE::FRONT);

	// 카메라 본인의 방향 정보를 축 기준으로 변환시킨 값
	Matrix matRotate = XMMatrixIdentity();
	matRotate._11 = vRight.x; matRotate._12 = vUp.x; matRotate._13 = vFront.x;
	matRotate._21 = vRight.y; matRotate._22 = vUp.y; matRotate._23 = vFront.y;
	matRotate._31 = vRight.z; matRotate._32 = vUp.z; matRotate._33 = vFront.z;

	// 카메라의 이동 행렬, 회전 행렬 곱하면 view 행렬이 나온다
	m_matView = matTrans * matRotate;

	//! 카메라 Projection 행렬 계산
	m_matProj = XMMatrixIdentity();

	if (PROJ_TYPE::ORTHOGRAPHIC == m_ProjType)
	{
		Vec2 vResololution = CDevice::GetInst()->GetRenderResolution();
		m_matProj = XMMatrixOrthographicLH(vResololution.x * m_Scale, (vResololution.x / m_AspectRatio) * m_Scale, 1.f, m_Far);
	}
	else // (PROJ_TYPE::PERSPECTIVE == m_ProjType)
	{
		m_matProj = XMMatrixPerspectiveFovLH(m_FOV, m_AspectRatio, m_Near, m_Far);
	}
}

void CCamera::render()
{
	// 계산한 view 행렬과 proj 행렬을 전역변수에 담아둔다.
	g_Transform.matView = m_matView;
	g_Transform.matProj = m_matProj;

	CLevel* pCurLevel = CUR_LEVEL;

	for (int i = 0; i < LAYER_MAX; ++i)
	{
		// 카메라가 찍도록 설정된 Layer 가 아니면 무시
		if (false == (m_bLayerRenderActive & (1 << i)))
			continue;

		CLayer* pLayer = pCurLevel->GetLayer(i);
		const vector<CGameObject*>& vecObjects = pLayer->GetLayerObjects();
		for (size_t i = 0; i < vecObjects.size(); ++i)
		{
			vecObjects[i]->render();
		}
	}
}


void CCamera::SetCameraPriority(int _Priority)
{
	m_CameraPriority = _Priority;
	if (0 <= m_CameraPriority) // 0보다 크면 RenderMgr에 등록해서 렌더에 관여하는 카메라가 될 수 있어요.
	{
		CRenderMgr::GetInst()->RegisterCamera(this, _Priority);
	}
}

void CCamera::LayerRenderActive(UINT _LayerNum, bool _bCheck)
{
	if (_bCheck)
	{
		m_bLayerRenderActive |= (1 << _LayerNum);
	}
	else
	{
		m_bLayerRenderActive &= ~(1 << _LayerNum);
	}
}

void CCamera::LayerRenderActive(const wstring& _strLayerName, bool _bCheck)
{
	CLevel* pCurLevel = CUR_LEVEL;
	CLayer* pLayer = pCurLevel->GetLayer(_strLayerName);

	if (nullptr == pLayer)
		return;

	int LayerNum = pLayer->GetLayerNum();
	LayerRenderActive(LayerNum, _bCheck);

}