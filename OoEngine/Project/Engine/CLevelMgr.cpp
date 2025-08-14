#include "pch.h"
#include "CLevelMgr.h"

#include "CDevice.h"
#include "CAssetMgr.h"
#include "CCollisionMgr.h"

#include "CLevel.h"
#include "CLayer.h"
#include "CGameObject.h"
#include "components.h"

#include "CPlayerScript.h"
#include "CCameraMoveScript.h"
#include "CMissileScript.h"

#include "CMesh.h"
#include "CGraphicsShader.h"
#include "CTexture.h"
#include "CPrefab.h"

#include "CSetColorShader.h"
#include "CStructuredBuffer.h"

CLevelMgr::CLevelMgr()
	: m_CurLevel(nullptr)
{

}

CLevelMgr::~CLevelMgr()
{
	if (nullptr != m_CurLevel)
		delete m_CurLevel;
}

void CLevelMgr::init()
{
	//! Test Part
	// Test Level
	m_CurLevel = new CLevel;
	m_CurLevel->GetLayer(0)->SetName(L"Default");
	m_CurLevel->GetLayer(1)->SetName(L"Background");
	m_CurLevel->GetLayer(2)->SetName(L"TileMap");
	m_CurLevel->GetLayer(3)->SetName(L"Player");
	m_CurLevel->GetLayer(4)->SetName(L"Monster");
	m_CurLevel->GetLayer(6)->SetName(L"Light");
	m_CurLevel->GetLayer(31)->SetName(L"UI");

	// Collision 설정
	CCollisionMgr::GetInst()->LayerCollisionActiveToggle(L"Player", L"Monster");
	CCollisionMgr::GetInst()->LayerCollisionActiveToggle(L"Monster", L"Monster");
	
	//! Prefab Test
	CreatePrefab();

	// Test Light2D GO 생성
	CGameObject* pLight = new CGameObject;
	pLight->SetName(L"Light1");
	pLight->AddComponent(new CTransform);
	pLight->AddComponent(new CLight2D);

	pLight->Transform()->SetRelativePos(Vec3(0.f, 0.f, 0.f));
	pLight->Light2D()->SetLightType(LIGHT_TYPE::DIRECTIONAL);
	pLight->Light2D()->SetLightColor(Vec3(0.f,0.f,0.f));
	pLight->Light2D()->SetAmbient(Vec3(1.f,1.f,1.f));
	//pLight->Light2D()->SetLightType(LIGHT_TYPE::POINT);
	//pLight->Light2D()->SetRadius(500.f);
	//pLight->Light2D()->SetLightColor(Vec3(1.f, 0.f, 0.f));
	m_CurLevel->AddObject(pLight, L"Light");
	
	//! Clone Test - Light2D
	//CGameObject* pLightClone = pLight->Clone();
	//pLightClone->Transform()->SetRelativePos(Vec3(-500.f, 0.f, 0.f));
	//m_CurLevel->AddObject(pLightClone, L"Light");

	// Main Camera Object 생성
	CGameObject* pCamObj = new CGameObject;
	pCamObj->SetName(L"MainCamera");
	pCamObj->AddComponent(new CTransform);
	pCamObj->AddComponent(new CCamera);
	pCamObj->AddComponent(new CCameraMoveScript);

	pCamObj->Transform()->SetRelativePos(Vec3(0.5f, 0.f, 0.f));
	pCamObj->Transform()->SetRelativeRotation(Vec3(0.f, 0.f, 0.f));

	pCamObj->Camera()->SetCameraPriority(0);
	pCamObj->Camera()->LayerRenderAllActive();
	pCamObj->Camera()->LayerRenderActive(L"UI", false);
	m_CurLevel->AddObject(pCamObj, 0);

	//! Clone Test - Camera
	//CGameObject* pCamClone = pCamObj->Clone();
	//pCamClone->Camera()->SetCameraPriority(0);
	//m_CurLevel->AddObject(pCamClone, 0);
	//delete pCamObj;

	// UI Camera Object
	pCamObj = new CGameObject;
	pCamObj->SetName(L"UICamera");
	pCamObj->AddComponent(new CTransform);
	pCamObj->AddComponent(new CCamera);

	pCamObj->Transform()->SetRelativePos(Vec3(0.5f, 0.f, 0.f));
	pCamObj->Transform()->SetRelativeRotation(Vec3(0.f, 0.f, 0.f));

	pCamObj->Camera()->SetCameraPriority(1);
	pCamObj->Camera()->LayerRenderActive(L"UI", true);

	m_CurLevel->AddObject(pCamObj, 0);

	// Test Player GO 생성
	CGameObject* pObj = nullptr;
	pObj = new CGameObject;
	pObj->SetName(L"Player");

	pObj->AddComponent(new CTransform);
	pObj->AddComponent(new CMeshRender);
	pObj->AddComponent(new CCollider2D);
	pObj->AddComponent(new CAnimator2D);
	pObj->AddComponent(new CPlayerScript);

	pObj->Transform()->SetRelativePos(Vec3(0.f, 0.f, 500.f));
	pObj->Transform()->SetRelativeScale(Vec3(100.f, 100.f, 1.f));

	pObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DMtrl"));

	pObj->Collider2D()->SetAbsolute(false);
	pObj->Collider2D()->SetOffsetScale(Vec2(1.f, 1.f));
	pObj->Collider2D()->SetOffsetPos(Vec2(0.f, 0.f));

	Ptr<CTexture> pAltasTex = CAssetMgr::GetInst()->Load<CTexture>(L"AnimAtlasTex", L"texture\\link.png");
	pObj->Animator2D()->Create(L"IDLE_FRONT", pAltasTex, Vec2(120.f, 130.f), Vec2(0.f, 0.f), Vec2(0.f, 0.f), 3, 10);
	pObj->Animator2D()->Create(L"IDlE_RIGHT", pAltasTex, Vec2(120.f, 130.f), Vec2(0.f, 390.f), Vec2(0.f, 0.f), 3, 1);
	pObj->Animator2D()->Play(L"IDLE_FRONT", true);

	m_CurLevel->AddObject(pObj, L"Player", false);

	//! Clone Test - GameObject 외 여러 다수 컴포넌트
	//CGameObject* CloneGO = pObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-200.f, 0.f, 500.f));
	//m_CurLevel->AddObject(CloneGO, L"Player", false);

	// Test Monster GO 생성 (Texture Create, CS Test 진행)
	CGameObject* pMonsterObj = new CGameObject;
	pMonsterObj->SetName(L"Monster");

	pMonsterObj->AddComponent(new CTransform);
	pMonsterObj->AddComponent(new CMeshRender);
	pMonsterObj->AddComponent(new CCollider2D);

	pMonsterObj->Transform()->SetAbsolute(false);
	pMonsterObj->Transform()->SetRelativePos(Vec3(200.f, 0.f, 500.f));
	pMonsterObj->Transform()->SetRelativeScale(Vec3(100.f, 100.f, 1.f));

	pMonsterObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pMonsterObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DMtrl"));
	////pMonsterObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DAlphaBlendMtrl"));

	Ptr<CTexture> pTex = CAssetMgr::GetInst()->Load<CTexture>(L"monsterTex", L"texture\\Character.png");
	pMonsterObj->MeshRender()->GetDynamicMaterial()->SetTexParam(TEX_0, pTex);

	pMonsterObj->Collider2D()->SetAbsolute(false);
	pMonsterObj->Collider2D()->SetOffsetScale(Vec2(1.f, 1.f));
	pMonsterObj->Collider2D()->SetOffsetPos(Vec2(0.f, 0.f));
	
	m_CurLevel->AddObject(pMonsterObj, L"Monster", false);

	//! Clone Test - 몬스터 및 머터리얼
	//CGameObject* CloneGO = pMonsterObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-200.f, 0.f, 500.f));
	//m_CurLevel->AddObject(CloneGO, L"Monster", false);

	// Test -> Player <-> Monster 자식 관계 
	//pObj->AddChild(pMonsterObj);

	//! AddObject는 자식 세팅이 끝난 후 진행하는 게 좋아보임.
	// 안 그러고 자식을 AddObject() 해버리는 실수를 한다면 자식 무소속이라 터짐.
	//! 자식은 일반적으로 레벨이 관리하는 오브젝트가 아니다! 헷갈리지마라.
	//! 부모가 레벨에 등록되면, 자식도 암묵적으로 포함된 걸로 간주하자.
	//! 자식일 때는 Transform->Absolute도 잘 설정하기
	//! 자식일 때는 Collider2D->Absolute도 잘 설정하기


	// Test UI GO 생성
	pObj = new CGameObject;
	pObj->SetName(L"UI");

	pObj->AddComponent(new CTransform);
	pObj->AddComponent(new CMeshRender);

	pObj->Transform()->SetRelativePos(Vec3(-590, 310.f, 500.f));
	pObj->Transform()->SetRelativeScale(Vec3(50.f, 50.f, 1.f));

	pObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DMtrl"));
	pObj->MeshRender()->GetMaterial()->SetTexParam(TEX_0, pTex);
	//pObj->MeshRender()->GetMaterial()->SetScalarParam<int>(SCALAR_PARAM::INT_0, 5);
	m_CurLevel->AddObject(pObj, L"UI", false);
	
	//! Clone Test - UI
	//CGameObject* CloneGO = pObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-500, 310.f, 500.f));
	//m_CurLevel->AddObject(CloneGO, L"UI", false);

	// Test BackGround GO 생성
	/*CGameObject* pBGObj = new CGameObject;
	pBGObj->SetName(L"Background");

	pBGObj->AddComponent(new CTransform);
	pBGObj->AddComponent(new CMeshRender);

	pBGObj->Transform()->SetRelativePos(Vec3(0, 0.f, 501));
	pBGObj->Transform()->SetRelativeScale(Vec3(1920.f, 1080.f, 1.f));

	pBGObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pBGObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"BackgroundMtrl"));
	pBGObj->MeshRender()->GetMaterial()->SetTexParam(TEX_0, CAssetMgr::GetInst()->Load<CTexture>(L"testBG.png", L"texture\\Background.jpg"));

	m_CurLevel->AddObject(pBGObj, L"Background");*/

	//! Clone Test - Script..
	//CGameObject * CloneGO = pBGObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-500, 310.f, 100.f));
	//m_CurLevel->AddObject(CloneGO, L"Background", false);

	// Test TileMap GO 생성
	CGameObject* pTileMapObj = new CGameObject;
	pTileMapObj->SetName(L"TileMap");

	pTileMapObj->AddComponent(new CTransform);
	pTileMapObj->AddComponent(new CTileMap);

	pTileMapObj->Transform()->SetRelativePos(Vec3(-500, 0.f, 500.f));
	//pTileMapObj->Transform()->SetRelativeScale(Vec3(400.f, 300.f, 1.f));
	
	pTileMapObj->TileMap()->SetAtlasTex(CAssetMgr::GetInst()->Load<CTexture>(L"tile.bmp", L"texture\\tile.bmp"));
	pTileMapObj->TileMap()->SetAtlasTileSize(Vec2(64.f, 64.f));
	pTileMapObj->TileMap()->SetTileSize(Vec2(64.f, 64.f));
	pTileMapObj->TileMap()->SetGridCount(3,3);

	m_CurLevel->AddObject(pTileMapObj, L"TileMap");

	// Test PostProcess GO 생성
	CGameObject* pPostProcessGO = new CGameObject;
	pPostProcessGO->SetName(L"pPostProcessGO");
	pPostProcessGO->AddComponent(new CTransform);
	pPostProcessGO->AddComponent(new CMeshRender);

	pPostProcessGO->Transform()->SetRelativePos(Vec3(200, 200.f, 400.f));
	pPostProcessGO->Transform()->SetRelativeScale(Vec3(100.f, 100.f, 1.f));

	pPostProcessGO->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pPostProcessGO->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"PP_DistortionMtrl"));
	pPostProcessGO->MeshRender()->GetMaterial()->SetTexParam(TEX_0, CAssetMgr::GetInst()->FindAsset<CTexture>(L"RenderTargetCopyTex"));
	pPostProcessGO->MeshRender()->GetMaterial()->SetTexParam(TEX_1, CAssetMgr::GetInst()->Load<CTexture>(L"noise\\noise_04.png", L"texture\\noise\\noise_04.png"));
	m_CurLevel->AddObject(pPostProcessGO, 0);

	//! Test Part End !

	// Mgr Init 끝내고 -> Level Begin
	// 추후에 레벨에 추가되는?(레벨이 시작된 후에 생성되는) GO는 Begin()이 안 들어오기 때문에
	// 스폰될 때 begin()이 실행됨.
	m_CurLevel->begin();
}

void CLevelMgr::tick()
{
	if (nullptr == m_CurLevel)
		return;

	// 이전 프레임에 등록된 레이어 별 GO들 clear..
	m_CurLevel->clear();

	m_CurLevel->tick();
	m_CurLevel->finaltick();
}

void CLevelMgr::CreatePrefab()
{
	//! Prefab Test
	// Prefab으로 만들 Particle GO
	CGameObject* pParticleObj = new CGameObject;
	pParticleObj->SetName(L"ParticleObj");
	pParticleObj->AddComponent(new CTransform);
	pParticleObj->AddComponent(new CParticleSystem);
	pParticleObj->ParticleSystem()->SetParticleTexture(CAssetMgr::GetInst()->Load<CTexture>(L"alphaCircle.png", L"texture\\alphaCircle.png"));

	// Prefab 애셋 생성
	CAssetMgr::GetInst()->AddAsset<CPrefab>(L"ParticlePrefab", new CPrefab(pParticleObj));

	// Prefab으로 만들 Missile GO
	CGameObject* pObj = nullptr;

	pObj = new CGameObject;
	pObj->SetName(L"Missile");
	pObj->AddComponent(new CTransform);
	pObj->AddComponent(new CMeshRender);
	pObj->AddComponent(new CMissileScript);

	pObj->Transform()->SetRelativeScale(Vec3(40.f, 40.f, 1.f));

	pObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DAlphaBlendMtrl"));

	CAssetMgr::GetInst()->AddAsset<CPrefab>(L"MissilePrefab", new CPrefab(pObj));
}