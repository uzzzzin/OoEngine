#include "pch.h"
#include "CRenderMgr.h"

#include "CTimeMgr.h"
#include "CDevice.h"
#include "CStructuredBuffer.h"
#include "CConstBuffer.h"
#include "CAssetMgr.h"
#include "CLevelMgr.h"
#include "CLevel.h"

#include "CCamera.h"
#include "CTransform.h"
#include "CLight2D.h"

#include "CMeshRender.h"

CRenderMgr::CRenderMgr()
	: m_debugGO(nullptr)
	, m_EditorCam(nullptr)
	, m_Light2DBuffer(nullptr)
	, m_debugOption(true)
{
	Render_Func = &CRenderMgr::render_play;
}

CRenderMgr::~CRenderMgr()
{
	if (m_debugGO != nullptr)
	{
		delete m_debugGO;
	}

	if (nullptr != m_Light2DBuffer)
	{
		delete m_Light2DBuffer;
	}
}

void CRenderMgr::init()
{
	// RenderTarget Texture를 복사받아올 Texture 생성.
	Vec2 Resolution = CDevice::GetInst()->GetRenderResolution();
	m_RenderTargetCopyTex = CAssetMgr::GetInst()->CreateTexture(L"RenderTargetCopyTex", Resolution.x, Resolution.y,
		DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_BIND_SHADER_RESOURCE);

	m_Light2DBuffer = new CStructuredBuffer;
	m_Light2DBuffer->SetName(L"m_Light2DBuffer");
	m_Light2DBuffer->Create(sizeof(tLightInfo), 1, SB_TYPE::READ_ONLY, true, nullptr);
	//m_Light2DBuffer->UpdateData(14);

	m_debugGO = new CGameObject;
	m_debugGO->AddComponent(new CTransform);
	m_debugGO->AddComponent(new CMeshRender);
}

void CRenderMgr::CopyRenderTargetTexture()
{
	Ptr<CTexture> srcTex = CAssetMgr::GetInst()->FindAsset<CTexture>(L"RenderTargetTex");
	CONTEXT->CopyResource(m_RenderTargetCopyTex->GetTex2D().Get(), srcTex->GetTex2D().Get());
}

void CRenderMgr::RegisterCamera(CCamera* _Cam, int _Idx) // Idx로 들어온 것은 카메라 고유의 Priority
{
	if (m_vecCam.size() <= _Idx + 1) // Vector에 자리가 마련되지도 않았는데 인덱스 위치에 꽂을 수 없잖아요.
	{
		m_vecCam.resize(_Idx + 1);
	}
	
	//// 만약 재Register Camera를 하는 경우 
	//// (이미 벡터에 등록된 카메라를 재등록하는 경우)
	//// 카메라 벡터를 순회해서 카메라 포인터를 찾고 벡터에서 지워주고 재등록 진행한다.
	//for (int i = 0; i < m_vecCam.size(); ++i)
	//{
	//	if (_Cam == m_vecCam[i]) // 카메라가 원래 벡터에 있던 거 --> 재등록 할거예요.
	//	{
	//		if (_Idx == i) // 기존에 등록한 Priority를 등록하는거면 재등록을 할 필요가 없음.
	//			return;
	//		else // _Idx != i 새로 지정할 Priority와 원래 카메라의 Priority가 같지 않을 때만
	//		{
	//			m_vecCam[i] = nullptr; // 재등록 할거니까 기존 자리는 비워준다.
	//		}
	//	}
	//}

	//TODO Camera Priority 설정에는 늘 주의해야 할 것 같음.
	// 동일한 Priority Index에 이미 다른 카메라가 존재하면 assert
	if(nullptr != m_vecCam[_Idx] && _Cam != m_vecCam[_Idx])
		assert(nullptr);

	// 카메라의 Priority와 Camera 벡터의 인덱스를 맞춰준다.(등록 !!)
	m_vecCam[_Idx] = _Cam;
}

void CRenderMgr::tick()
{
	if (nullptr == CUR_LEVEL)
		return;

	// SwapChain의 백버퍼를 우리의 렌더타겟으로 재지정
	Ptr<CTexture> pRTTex = CAssetMgr::GetInst()->FindAsset<CTexture>(L"RenderTargetTex");
	Ptr<CTexture> pDSTex = CAssetMgr::GetInst()->FindAsset<CTexture>(L"DepthStencilTex");
	CONTEXT->OMSetRenderTargets(1, pRTTex->GetRTV().GetAddressOf(), pDSTex->GetDSV().Get());

	float ClearColor[4] = { 0.2f, 0.2f, 0.2f, 1.f };
	CDevice::GetInst()->ClearRenderTarget(ClearColor);

	UpdateData();
	render();
	//render_play();
	//render_editor();
	ClearData();
}

void CRenderMgr::render()
{
	(this->*Render_Func)();
}

void CRenderMgr::render_play()
{
	for (size_t i = 0; i < m_vecCam.size(); ++i)
	{
		if (nullptr == m_vecCam[i])
			continue;

		m_vecCam[i]->render(); // 렌더링 순서에 따라 렌더링 진행해요.
		render_debug();
	}
}

void CRenderMgr::render_editor()
{
	if (nullptr != m_EditorCam)
	{
		m_EditorCam->render();
		//TODO Debug 함수보면 m_vecCam이 있는데 그거때문에 벡터 사이즈 터짐
		// Editor용 debug 함수 만들어야 할 듯
		render_debug();
	}
}

void CRenderMgr::render_debug()
{
	//TODO 나중에 카메라에 맞춰서 분기처리 다시 고민하러 오기
	// TODO 지금은 임시 상태임
	//CLevel* pCurLevel = CUR_LEVEL;
	//if (LEVEL_STATE::PLAY == pCurLevel->GetState())
	//{
	//	g_Transform.matView = m_vecCam[0]->GetViewMat(); // 0번째 Cam 임시
	//	g_Transform.matProj = m_vecCam[0]->GetProjMat();
	//}
	//else // LEVEL_STATE::PAUSE, STOP
	//{
	//	g_Transform.matView = m_EditorCam->GetViewMat(); // 0번째 Cam 임시
	//	g_Transform.matProj = m_EditorCam->GetProjMat();
	//}

	list<tDebugShapeInfo>::iterator iter = m_debugShapeInfoList.begin();
	for (; iter != m_debugShapeInfoList.end();)
	{
		switch ((*iter).eShape)
		{
		case DEBUG_SHAPE::RECT:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh_Debug"));
			break;
		case DEBUG_SHAPE::CIRCLE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"CircleMesh_Debug"));
			break;
		case DEBUG_SHAPE::CROSS:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"CrossMesh"));
			break;
		case DEBUG_SHAPE::CUBE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"CubeMesh"));
			break;
		case DEBUG_SHAPE::SPHERE:
			m_debugGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"SphereMesh"));
			break;
		default:
			break;
		}

		m_debugGO->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"DebugMtrl"));
		m_debugGO->MeshRender()->GetMaterial()->SetScalarParam(VEC4_0, (*iter).vColor);

		D3D11_PRIMITIVE_TOPOLOGY PrevTopology = m_debugGO->MeshRender()->GetMaterial()->GetShader()->GetTopology();
		if (DEBUG_SHAPE::CROSS == (*iter).eShape)
		{
			// 정점 두개씩 끊어서 성분을 만듦.
			m_debugGO->MeshRender()->GetMaterial()->GetShader()->SetTopology(D3D11_PRIMITIVE_TOPOLOGY::D3D10_PRIMITIVE_TOPOLOGY_LINELIST);
		}

		m_debugGO->Transform()->SetWorldMat((*iter).matWorld);
		m_debugGO->Transform()->UpdateData();
		m_debugGO->render();

		m_debugGO->MeshRender()->GetMaterial()->GetShader()->SetTopology(PrevTopology);

		(*iter).fDuration += DT;
		if ((*iter).fLifeTime <= (*iter).fDuration)
		{
			iter = m_debugShapeInfoList.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void CRenderMgr::UpdateData()
{
	g_GlobalData.g_Light2DCount = (int)m_vecLight2DGO.size();
	//g_Global.g_Light3DCount = (int)m_vecLight3DGO.size();

	// 전역 데이터 업데이트
	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::GLOBAL_DATA);
	pCB->SetData(&g_GlobalData);
	pCB->UpdateData();
	pCB->UpdateData_CS();

	// Light2D 광원 데이터 업데이트
	static vector<tLightInfo> info{};	

	for (int i = 0; i < m_vecLight2DGO.size(); ++i)
	{
		const tLightInfo& pInfo = m_vecLight2DGO[i]->GetLightInfo();
		info.push_back(pInfo);
	}

	if (!info.empty())
	{
		m_Light2DBuffer->SetData(info.data(), m_vecLight2DGO.size());
	}

	m_Light2DBuffer->UpdateData(14);
	info.clear();
}