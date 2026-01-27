#include "pch.h"
#include "CCamera.h"

#include "CDevice.h"

#include "CRenderMgr.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CLayer.h"

#include "CGameObject.h"
#include "CTransform.h"
#include "CRenderComponent.h"

CCamera::CCamera()
	: CComponent(COMPONENT_TYPE::CAMERA)
	, m_CameraPriority(-1) // -1이면 RenderManager에 등록되어 있지 않았다는 것.
	, m_ProjType(PROJ_TYPE::PERSPECTIVE)
	, m_FOV(XM_PI / 2.f)
	, m_Width(2000.f)
	, m_Scale(1.f)
	, m_AspectRatio(1.f)
	, m_Far(10000.f)
	, m_Near(1.f)
	, m_bLayerRenderActive(0)
{
	Vec2 vResol = CDevice::GetInst()->GetRenderResolution();
	m_AspectRatio = vResol.x / vResol.y;
}

CCamera::CCamera(const CCamera& _Other)
	: CComponent(_Other)
	, m_CameraPriority(-1)
	, m_ProjType(_Other.m_ProjType)
	, m_AspectRatio(_Other.m_AspectRatio)
	, m_Near(_Other.m_Near)
	, m_Far(_Other.m_Far)
	, m_FOV(_Other.m_FOV)
	, m_Width(_Other.m_Width)
	, m_Scale(_Other.m_Scale)
	, m_bLayerRenderActive(_Other.m_bLayerRenderActive)
{
}

CCamera::~CCamera()
{
}

void CCamera::finaltick()
{
	//!? 카메라의 View 행렬
	// (카메라가 어떤 방향을 보고 있는지 알고 싶은 것, Z축만을 가리키고 있는 일이 드물기 때문.)
	//!? View에서의 카메라 방향이 중요한 이유
	// 로컬, 월드에서는 카메라의 방향이라는 게 정의되지만, 뷰에서는 카메라의 방향을 정의하기엔 모호해짐.
	// 왜냐하면
	// 월드를 통해 계산한 카메라의 방향과 위치를 근거로 View Space 부턴 카메라를 기준으로 다른 오브젝트들의 TRS를 바꾸기 때문이다.
	//!? 카메라의 ViewMatrix는 카메라의 World를 반영해 다른 오브젝트들을 반대로 돌리는 도구라고 보는 게 좋을 것 같다.
	
	//! // 카메라 view 행렬 계산-----------------------------------------------------
	// 카메라를 원점으로 이동시킴 -> 이동 행렬
	Vec3 vCamPos = Transform()->GetRelativePos();
	Matrix matTrans = XMMatrixTranslation(-vCamPos.x, -vCamPos.y, -vCamPos.z);

	// 카메라의 World 방향을 가져온다.
	Vec3 vRight = Transform()->GetWorldDir(DIR_TYPE::RIGHT);
	Vec3 vUp = Transform()->GetWorldDir(DIR_TYPE::UP);
	Vec3 vFront = Transform()->GetWorldDir(DIR_TYPE::FRONT);

	// World 방향 행렬 * View 방향 행렬 = Projection 방향 행렬
	// 이 식에서 Camera의 World 방향 행렬과 Projection 방향 행렬은 알고 있음.
	// World는 위에서 구한 R,U,F --> Local에서 카메라 기저축 기준으로 변환된 값이라 단위 직교 행렬임.
	// Projection은 Z축을 향한 카메라의 기저축인 100,010,001 단위 행렬이다.

	//! 즉, 카메라의 View 행렬 == World 방향정보를 담은 행렬의 전치행렬 !!!!
	Matrix matRotate = XMMatrixIdentity();
	matRotate._11 = vRight.x; matRotate._12 = vUp.x; matRotate._13 = vFront.x;
	matRotate._21 = vRight.y; matRotate._22 = vUp.y; matRotate._23 = vFront.y;
	matRotate._31 = vRight.z; matRotate._32 = vUp.z; matRotate._33 = vFront.z;

	// 카메라의 이동 행렬, 회전 행렬 곱하면 view 행렬이 나온다. (카메라가 보고 있는 방향)
	m_matView = matTrans * matRotate;

	//! 카메라 Projection 행렬 계산-------------------------------------------------
	m_matProj = XMMatrixIdentity();

	if (PROJ_TYPE::ORTHOGRAPHIC == m_ProjType)
	{
		Vec2 vResololution = CDevice::GetInst()->GetRenderResolution();
		//m_matProj = XMMatrixOrthographicLH(vResololution.x * m_Scale, (vResololution.x / m_AspectRatio) * m_Scale, 1.f, m_Far);
		m_matProj = XMMatrixOrthographicLH(m_Width * m_Scale, (m_Width / m_AspectRatio) * m_Scale, m_Near, m_Far);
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

	SortGOByShaderDomain();

	// 렌더되기로 한 레이어 GO 구분 후, Domain에 따라 또 구별된 GO들의 렌더링 순서를 정렬해 렌더링해요.
	render_opaque();
	render_masked();
	render_transparent();
	render_postprocess();
}

void CCamera::render_opaque()
{
	if (0 != m_vecOpaqueGO.size())
	{
		for (size_t i = 0; i < m_vecOpaqueGO.size(); ++i)
		{
			m_vecOpaqueGO[i]->render();
		}
		m_vecOpaqueGO.clear();
	}
}

void CCamera::render_masked()
{
	if (0 != m_vecMaskedGO.size())
	{
		for (size_t i = 0; i < m_vecMaskedGO.size(); ++i)
		{
			m_vecMaskedGO[i]->render();
		}
		m_vecMaskedGO.clear();
	}
}

void CCamera::render_transparent()
{
	if (0 != m_vecTransparentGO.size())
	{
		for (size_t i = 0; i < m_vecTransparentGO.size(); ++i)
		{
			m_vecTransparentGO[i]->render();
		}
		m_vecTransparentGO.clear();
	}
}

void CCamera::render_postprocess()
{
	if (0 != m_vecPostProcessGO.size())
	{
		for (size_t i = 0; i < m_vecPostProcessGO.size(); ++i)
		{
			CRenderMgr::GetInst()->CopyRenderTargetTexture();
			// 지금 프레임의 렌더 타겟 텍스쳐를 복사해온다.
			m_vecPostProcessGO[i]->render();
		}
		m_vecPostProcessGO.clear();
	}
}

//void CCamera::render(vector<CGameObject*>& _vecGO)
//{
//	if (0 != _vecGO.size())
//	{
//		for (size_t i = 0; i < _vecGO.size(); ++i)
//		{
//			_vecGO[i]->render();
//		}
//		_vecGO.clear();
//	}
//}

void CCamera::SortGOByShaderDomain()
{
	CLevel* pCurLevel = CUR_LEVEL;

	for (int i = 0; i < LAYER_MAX; ++i)
	{
		// 카메라가 찍도록 설정된 Layer 가 아니면 무시해요.
		if (false == (m_bLayerRenderActive & (1 << i)))
			continue;

		CLayer* pLayer = pCurLevel->GetLayer(i);
		const vector<CGameObject*>& vecObjects = pLayer->GetLayerObjects();
		for (int j = 0; j < vecObjects.size(); ++j)
		{
			// Render Component, Mesh, Material, Shader 존재 확인
			if (!(vecObjects[j]->GetRenderComponent()
				&& vecObjects[j]->GetRenderComponent()->GetMesh().Get()
				&& vecObjects[j]->GetRenderComponent()->GetMaterial().Get()
				&& vecObjects[j]->GetRenderComponent()->GetMaterial()->GetShader().Get()))
			{
				continue; // 하나라도 없으면 false라 continue
			}

			SHADER_DOMAIN domain = vecObjects[j]->GetRenderComponent()->GetMaterial()->GetShader()->GetDomain();

			switch (domain)
			{
			case SHADER_DOMAIN::DOMAIN_OPAQUE:
				m_vecOpaqueGO.push_back(vecObjects[j]);
				break;
			case SHADER_DOMAIN::DOMAIN_MASKED:
				m_vecMaskedGO.push_back(vecObjects[j]);
				break;
			case SHADER_DOMAIN::DOMAIN_TRANSPARENT:
				m_vecTransparentGO.push_back(vecObjects[j]);
				break;
			case SHADER_DOMAIN::DOMAIN_POSTPROCESS:
				m_vecPostProcessGO.push_back(vecObjects[j]);
				break;
			case SHADER_DOMAIN::DOMAIN_DEBUG:
				break;
			}
		}
	}
}

void CCamera::begin()
{
	// 레벨이 시작될 때 카메라를 RenderMgr 에 등록
	CRenderMgr::GetInst()->RegisterCamera(this, m_CameraPriority);
}


void CCamera::SetCameraPriority(int _Priority)
{
	// 이 함수에서는 Priority 값	세팅하고 렌더매니저에 (this)카메라를 등록.
	m_CameraPriority = _Priority;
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

void CCamera::LayerRenderActiveToggle(UINT _LayerNum)
{
	m_bLayerRenderActive ^= (1u << _LayerNum);
}


void CCamera::SaveToFile(FILE* _File)
{
	fwrite(&m_ProjType, sizeof(PROJ_TYPE), 1, _File);
	fwrite(&m_CameraPriority, sizeof(int), 1, _File);
	fwrite(&m_FOV, sizeof(float), 1, _File);
	fwrite(&m_Far, sizeof(float), 1, _File);
	fwrite(&m_Width, sizeof(float), 1, _File);
	fwrite(&m_AspectRatio, sizeof(float), 1, _File);
	fwrite(&m_Scale, sizeof(float), 1, _File);
	fwrite(&m_bLayerRenderActive, sizeof(UINT), 1, _File);
}

void CCamera::LoadFromFile(FILE* _File)
{
	fread(&m_ProjType, sizeof(PROJ_TYPE), 1, _File);
	fread(&m_CameraPriority, sizeof(int), 1, _File);
	fread(&m_FOV, sizeof(float), 1, _File);
	fread(&m_Far, sizeof(float), 1, _File);
	fread(&m_Width, sizeof(float), 1, _File);
	fread(&m_AspectRatio, sizeof(float), 1, _File);
	fread(&m_Scale, sizeof(float), 1, _File);
	fread(&m_bLayerRenderActive, sizeof(UINT), 1, _File);
}