#include "pch.h"
#include "CTestLevel.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>
#include <Engine/assets.h>
#include <Engine/CAnim.h>

#include <Engine/CCollisionMgr.h>
#include <Engine/CAssetMgr.h>

#include <CLevelSaveLoad.h>
#include <Scripts/CPlayerScript.h>
#include <Scripts/CCameraMoveScript.h>
#include <Scripts/CMissileScript.h>

void CTestLevel::CreateTestLevel()
{
	//CLevel* pLevel = new CLevel;

	wstring path = CPathMgr::GetContentPath();
	path += L"level\\mapTest.lv";
	CLevel* pLoadedLevel = CLevelSaveLoad::LoadLevel(path);
	GamePlayStatic::ChangeLevel(pLoadedLevel, LEVEL_STATE::STOP);
	return;

	//! Sound Test
	/*Ptr<CSound> pSound = CAssetMgr::GetInst()->FindAsset<CSound>(L"sound\\testBGM.wav");
	pSound->play(1, 0.5f);*/

	//! Test Part
	// Test Level
	CLevel* pLevel = new CLevel;

	//TODO Player, UI 레이어 셋 네임 주석을 해버리면 ... 릭 생겨요
	//TODO AddObject를 레이어 이름으로 했을 때.. 릭이 생김.. 레이어 넘버로 넣으면 안 생겨요..
	//pLevel->GetLayer(0)->SetName(L"Default");
	//pLevel->GetLayer(1)->SetName(L"Background");
	//pLevel->GetLayer(2)->SetName(L"TileMap");
	//pLevel->GetLayer(3)->SetName(L"Player");
	//pLevel->GetLayer(4)->SetName(L"Monster");
	//pLevel->GetLayer(6)->SetName(L"Light");
	//pLevel->GetLayer(31)->SetName(L"UI");
	
	////! TileMapEditor Test!!!! 임시
	//// Test TileMap GO 생성
	CGameObject* pTileMapObj = new CGameObject;
	//pTileMapObj->SetName(L"TileMap");

	//pTileMapObj->AddComponent(new CTransform);
	//pTileMapObj->AddComponent(new CTileMap);

	//pTileMapObj->Transform()->SetRelativePos(Vec3(0.f, 0.f, 500.f));
	//pTileMapObj->TileMap()->SetAtlasTex(CAssetMgr::GetInst()->Load<CTexture>(L"texture\\tile.bmp", L"texture\\tile.bmp"));
	//pTileMapObj->TileMap()->SetAtlasTileSize(Vec2(64.f, 64.f));
	//pTileMapObj->TileMap()->SetTileSize(Vec2(64.f, 64.f));
	//pTileMapObj->TileMap()->SetGridCount(3, 3);
	//pLevel->AddObject(pTileMapObj, 2);

	//// Main Camera Object 생성
	CGameObject* pCamObj = new CGameObject;
	pCamObj->SetName(L"MainCamera");
	pCamObj->AddComponent(new CTransform);
	pCamObj->AddComponent(new CCamera);
	pCamObj->AddComponent(new CCameraMoveScript);

	pCamObj->Transform()->SetRelativePos(Vec3(0.5f, 0.f, 0.f));
	pCamObj->Transform()->SetRelativeRotation(Vec3(0.f, 0.f, 0.f));

	pCamObj->Camera()->SetCameraPriority(0);
	pCamObj->Camera()->LayerRenderAllActive();
	pCamObj->Camera()->LayerRenderActive(31, false);
	pLevel->AddObject(pCamObj, 0);

	//! Prefab Test
	//CreatePrefab();

	//! Level SaveLoad Test
	//GamePlayStatic::ChangeLevel(pLevel, LEVEL_STATE::STOP);
	//return;

	// Collision 설정
	//CCollisionMgr::GetInst()->LayerCollisionActiveToggle(L"Player", L"Monster");
	//CCollisionMgr::GetInst()->LayerCollisionActiveToggle(L"Monster", L"Monster");
	CCollisionMgr::GetInst()->LayerCollisionActiveToggle(3,4);
	CCollisionMgr::GetInst()->LayerCollisionActiveToggle(4,4);

	// Test Light2D GO 생성
	CGameObject* pLight = new CGameObject;
	pLight->SetName(L"Light1");
	pLight->AddComponent(new CTransform);
	pLight->AddComponent(new CLight2D);

	pLight->Transform()->SetRelativePos(Vec3(0.f, 0.f, 0.f));
	pLight->Light2D()->SetLightType(LIGHT_TYPE::DIRECTIONAL);
	pLight->Light2D()->SetLightColor(Vec3(0.f, 0.f, 0.f));
	pLight->Light2D()->SetAmbient(Vec3(1.f, 1.f, 1.f));
	//pLight->Light2D()->SetLightType(LIGHT_TYPE::POINT);
	pLight->Light2D()->SetRadius(500.f);
	//pLight->Light2D()->SetLightColor(Vec3(1.f, 0.f, 0.f));
	pLevel->AddObject(pLight, 6);

	//! Clone Test - Light2D
	//CGameObject* pLightClone = pLight->Clone();
	//pLightClone->Transform()->SetRelativePos(Vec3(-500.f, 0.f, 0.f));
	//m_CurLevel->AddObject(pLightClone, L"Light");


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
	pCamObj->Camera()->LayerRenderActive(31, true);

	pLevel->AddObject(pCamObj, 0);

	// Test Player GO 생성
	CGameObject* pObj = nullptr;
	pObj = new CGameObject;
	pObj->SetName(L"Player");

	pObj->AddComponent(new CTransform);
	pObj->AddComponent(new CMeshRender);
	pObj->AddComponent(new CCollider2D);
	pObj->AddComponent(new CAnimator2D);
	pObj->AddComponent(new CPlayerScript);
	pObj->AddComponent(new CStateMachine);
	pObj->AddComponent(new CMovement);

	pObj->Transform()->SetRelativePos(Vec3(0.f, 0.f, 500.f));
	pObj->Transform()->SetRelativeScale(Vec3(100.f, 100.f, 1.f));

	pObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DMtrl"));
	pObj->MeshRender()->SetDynamicMtrlScalarParam(INT_1, 5);

	pObj->Collider2D()->SetAbsolute(false);
	pObj->Collider2D()->SetOffsetScale(Vec2(1.f, 1.f));
	pObj->Collider2D()->SetOffsetPos(Vec2(0.f, 0.f));

	Ptr<CTexture> pAltasTex = CAssetMgr::GetInst()->Load<CTexture>(L"texture\\link.png", L"texture\\link.png");
	pObj->Animator2D()->Create(L"IDLE_FRONT", pAltasTex, Vec2(120.f, 130.f), Vec2(0.f, 0.f), Vec2(0.f, 0.f), 3, 10);
	pObj->Animator2D()->Create(L"IDlE_RIGHT", pAltasTex, Vec2(120.f, 130.f), Vec2(0.f, 390.f), Vec2(0.f, 0.f), 3, 1);
	
	vector<tAnimFrm> testVec;
	for (int i = 0; i < 10; ++i)
	{
		tAnimFrm frm;
		frm.vSliceSize = Vec2(120.f, 130.f);
		frm.vLeftTop = Vec2(120 * i, 650.f);
		frm.vOffset = Vec2(0.f, 0.f);
		frm.Duration = 0.07f;
		testVec.push_back(frm);
	}

	pObj->Animator2D()->Create(L"TEST", pAltasTex, testVec);
	pObj->Animator2D()->Play(L"TEST", true);

	pObj->StateMachine()->SetFSM(CAssetMgr::GetInst()->Load<CFSM>(L"fsm\\test.fsm", L"fsm\\test.fsm"));

	pObj->Movement()->SetUseGravity(false);
	//pLevel->AddObject(pObj, L"Player", false);

	//! Clone Test - GameObject 외 여러 다수 컴포넌트
	//CGameObject* CloneGO = pObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-200.f, 0.f, 500.f));
	//pLevel->AddObject(CloneGO, L"Player", false);

	// Test Monster GO 생성 (Texture Create, CS Test 진행)
	CGameObject* pMonsterObj = new CGameObject;
	pMonsterObj->SetName(L"Monster");

	pMonsterObj->AddComponent(new CTransform);
	pMonsterObj->AddComponent(new CMeshRender);
	pMonsterObj->AddComponent(new CCollider2D);

	pMonsterObj->Transform()->SetAbsolute(true);
	pMonsterObj->Transform()->SetRelativePos(Vec3(200.f, 0.f, 500.f));
	pMonsterObj->Transform()->SetRelativeScale(Vec3(100.f, 100.f, 1.f));

	pMonsterObj->MeshRender()->SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	pMonsterObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DMtrl"));
	////pMonsterObj->MeshRender()->SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"Std2DAlphaBlendMtrl"));

	Ptr<CTexture> pTex = CAssetMgr::GetInst()->Load<CTexture>(L"texture\\Character.png", L"texture\\Character.png");
	pMonsterObj->MeshRender()->SetDynamicMtrlTexParam(TEX_0, pTex);
	//pMonsterObj->MeshRender()->GetDynamicMaterial()->SetTexParam(TEX_0, pTex);

	pMonsterObj->Collider2D()->SetAbsolute(false);
	pMonsterObj->Collider2D()->SetOffsetScale(Vec2(1.f, 1.f));
	pMonsterObj->Collider2D()->SetOffsetPos(Vec2(0.f, 0.f));

	//pLevel->AddObject(pMonsterObj, L"Monster", false);

	//! Clone Test - 몬스터 및 머터리얼
	//CGameObject* CloneGO = pMonsterObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-200.f, 0.f, 500.f));
	//m_CurLevel->AddObject(CloneGO, L"Monster", false);

	// Test -> Player <-> Monster 자식 관계 
	pObj->AddChild(pMonsterObj, 4);
	pLevel->AddObject(pObj, 1, false);
	

	//! AddObject는 자식 세팅이 끝난 후 진행하는 게 좋아보임.
	// 안 그러고 자식을 AddObject() 해버리는 실수를 한다면 자식 무소속이라 터짐.
	//! 자식은 일반적으로 레벨이 관리하는 오브젝트가 아니다! 헷갈리지마라.
	//! 부모가 레벨에 등록되면, 자식도 암묵적으로 포함된 걸로 간주하자.
	//! 자식일 때는 Transform->Absolute도 잘 설정하기, Scale도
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
	pLevel->AddObject(pObj, 31, false);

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

	pLevel->AddObject(pBGObj, L"Background");*/

	//! Clone Test - Script..
	//CGameObject * CloneGO = pBGObj->Clone();
	//CloneGO->Transform()->SetRelativePos(Vec3(-500, 310.f, 100.f));
	//m_CurLevel->AddObject(CloneGO, L"Background", false);

	// Test TileMap GO 생성
	//pTileMapObj = new CGameObject;
	//pTileMapObj->SetName(L"TileMap");

	//pTileMapObj->AddComponent(new CTransform);
	//pTileMapObj->AddComponent(new CTileMap);

	//pTileMapObj->Transform()->SetRelativePos(Vec3(-500, 0.f, 500.f));
	////pTileMapObj->Transform()->SetRelativeScale(Vec3(400.f, 300.f, 1.f));

	//pTileMapObj->TileMap()->SetAtlasTex(CAssetMgr::GetInst()->Load<CTexture>(L"texture\\tile.bmp", L"texture\\tile.bmp"));
	//pTileMapObj->TileMap()->SetAtlasTileSize(Vec2(64.f, 64.f));
	//pTileMapObj->TileMap()->SetTileSize(Vec2(64.f, 64.f));
	//pTileMapObj->TileMap()->SetGridCount(3, 3);

	//pLevel->AddObject(pTileMapObj, 2);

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
	pPostProcessGO->MeshRender()->GetMaterial()->SetTexParam(TEX_1, CAssetMgr::GetInst()->Load<CTexture>(L"texture\\noise\\noise_04.png", L"texture\\noise\\noise_04.png"));
	pLevel->AddObject(pPostProcessGO, 0);

	// Test ParticleSystem GO 생성
	CGameObject* pParticle = new CGameObject;
	pParticle->SetName(L"Particle");
	pParticle->AddComponent(new CTransform);
	pParticle->AddComponent(new CParticleSystem);

	pParticle->Transform()->SetRelativePos(Vec3(0.f, 0.f, 500.f));
	pParticle->ParticleSystem()->SetParticleTexture(CAssetMgr::GetInst()->FindAsset<CTexture>(L"texture\\alphaCircle.png"));

	pLevel->AddObject(pParticle, 0);
	//! Test Part End !

	//// Mgr Init 끝내고 -> Level Begin
	//// 추후에 레벨에 추가되는?(레벨이 시작된 후에 생성되는) GO는 Begin()이 안 들어오기 때문에
	//// 스폰될 때 begin()이 실행됨.
	//pLevel->begin();
	GamePlayStatic::ChangeLevel(pLevel, LEVEL_STATE::STOP);
}

void CTestLevel::CreatePrefab()
{
	//! Prefab Test
	// Prefab으로 만들 Particle GO
	CGameObject* pParticleObj = new CGameObject;
	pParticleObj->SetName(L"ParticleObj");
	pParticleObj->AddComponent(new CTransform);
	pParticleObj->AddComponent(new CParticleSystem);
	pParticleObj->ParticleSystem()->SetParticleTexture(CAssetMgr::GetInst()->Load<CTexture>(L"texture\\alphaCircle.png", L"texture\\alphaCircle.png"));

	// Prefab 애셋 생성
	Ptr<CPrefab> pTestPrefab = new CPrefab(pParticleObj);
	CAssetMgr::GetInst()->AddAsset<CPrefab>(L"ParticlePrefab", pTestPrefab);

	// Prefab SaveLoad Test
	wstring path = CPathMgr::GetContentPath();
	pTestPrefab->Save(path + L"prefab\\particle.pref");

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

	pTestPrefab = new CPrefab(pObj);
	CAssetMgr::GetInst()->AddAsset<CPrefab>(L"MissilePrefab", pTestPrefab);

	pTestPrefab->Save(path + L"prefab\\missile.pref");
}