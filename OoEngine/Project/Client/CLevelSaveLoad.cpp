#include "pch.h"
#include "CLevelSaveLoad.h"

#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/CComponent.h>
#include <Engine/CCollisionMgr.h>
#include <Engine/components.h>
#include <Engine/CScript.h>
#include <Scripts/CScriptMgr.h>

void CLevelSaveLoad::SaveLevel(CLevel* _Level, const wstring& _FilePath)
{
	assert(_Level);
	// Level State 경고
	if (LEVEL_STATE::STOP != _Level->GetState())
	{
		wstring msg = L"레벨을 STOP 상태로 변경 후, 레벨 세이브를 진행해주세요.";
		MessageBox(nullptr, msg.c_str(), L"다시 시도 바람..", MB_OK);
		return;
	}

	FILE* pFile = nullptr;

	errno_t err = _wfopen_s(&pFile, _FilePath.c_str(), L"wb");
	if (err != 0 || nullptr == pFile)
	{
		wstring msg = _FilePath;
		msg += L"\n레벨 저장에 실패했습니다.";
		MessageBox(nullptr, msg.c_str(), L"File Save Failed", MB_OK);
		return;
		//wchar_t buf[256];
		//swprintf_s(buf, L"파일 열기 실패!\n경로: %s\nerrno: %d", _FilePath.c_str(), err);
		//MessageBox(nullptr,buf, L"File Save Failed", MB_OK);
		//return;
	}

	// 1. Level Name 저장
	SaveWString(_Level->GetName(), pFile);

	// 2. Level Layer 저장
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		SaveLayer(_Level->GetLayer(i), pFile);
	}

	// 3. Layer Collision Check 저장
	CCollisionMgr::GetInst()->SaveToFile(pFile);

	wstring msg = _FilePath;
	msg += L" 레벨이 정상적으로 저장되었습니다.";
	MessageBox(nullptr, msg.c_str(), L"Level Save Succeed!!", MB_OK);

	fclose(pFile);
}

void CLevelSaveLoad::SaveLayer(CLayer* _Layer, FILE* _File)
{
	// 3. Layer Name 저장
	SaveWString(_Layer->GetName(), _File);

	// 4. Layer가 보유하고 있는 ParentGO 개수 저장
	const vector<CGameObject*>& vecGO = _Layer->GetParentObjects();
	size_t GOCount = vecGO.size();
	fwrite(&GOCount, sizeof(size_t), 1, _File);

	// 5. Layer GO 저장 (Child GO까지 진행)
	for (size_t i = 0; i < vecGO.size(); ++i)
	{
		SaveGameObject(vecGO[i], _File);
	}
}

void CLevelSaveLoad::SaveGameObject(CGameObject* _GO, FILE* _File)
{
	// 6. GO Name 저장
	SaveWString(_GO->GetName(), _File);

	// 7. GO LayerIdx 저장
	int LayerIdx = _GO->GetLayerIdx();
	fwrite(&LayerIdx, sizeof(int), 1, _File);

	// (Component 저장)
	UINT i = 0;
	for (; i < (UINT)COMPONENT_TYPE::END; ++i)
	{
		CComponent* pCom = _GO->GetComponent((COMPONENT_TYPE)i);
		if (nullptr == pCom)
			continue;

		// 8. Component Type 저장
		fwrite(&i, sizeof(UINT), 1, _File);

		//// 9. Component Name 저장
		//SaveWString(pCom->GetName(), _File);

		// 9. 해당 Component Save
		pCom->SaveToFile(_File);
	}

	// 10. Load 때 필요한 컴포넌트 끝 지점 저장
	fwrite(&i, sizeof(UINT), 1, _File);

	// (Script 저장)
	const vector<CScript*>& vecScripts = _GO->GetScripts();

	// 11. Script 개수 저장
	size_t scriptCount = vecScripts.size();
	fwrite(&scriptCount, sizeof(size_t), 1, _File);

	// 12. Script Name, Script의 Save 할 것들 저장
	for (size_t i = 0; i < vecScripts.size(); ++i)
	{
		wstring scriptName = CScriptMgr::GetScriptName(vecScripts[i]);
		SaveWString(scriptName, _File);
		vecScripts[i]->SaveToFile(_File);
	}

	// (자식 GO가 있다면 자식 GO 정보 저장 (재귀))
	const vector<CGameObject*>& vecChildren = _GO->GetChildren();

	// 13. 자식GO 개수 저장
	size_t childCount = vecChildren.size();
	fwrite(&childCount, sizeof(size_t), 1, _File);

	// 14. 자식 GO 저장
	for (size_t i = 0; i < childCount; ++i)
	{
		SaveGameObject(vecChildren[i], _File);
	}
}

CLevel* CLevelSaveLoad::LoadLevel(const wstring& _FilePath)
{
	FILE* pFile = nullptr;

	_wfopen_s(&pFile, _FilePath.c_str(), L"rb");


	if (nullptr == pFile)
	{
		wstring msg = _FilePath;
		msg += L"레벨 경로가 올바르지 않거나, 레벨이 없음";
		MessageBox(nullptr, msg.c_str(), L"Level Load Failed..", MB_OK);
		return nullptr;
	}

	CLevel* pLevel = new CLevel;

	// 1. Level Name 로드
	wstring strLevelName;
	LoadWString(strLevelName, pFile);
	pLevel->SetName(strLevelName);

	// 2. Level Layer 로드
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		LoadLayer(pLevel->GetLayer(i), pFile);
	}

	// 3. Layer Collision Check 로드
	CCollisionMgr::GetInst()->LoadFromFile(pFile);

	fclose(pFile);

	return pLevel;
}

void CLevelSaveLoad::LoadLayer(CLayer* _Layer, FILE* _File)
{
	// 3. Layer Name 로드
	wstring strLayerName;
	LoadWString(strLayerName, _File);
	_Layer->SetName(strLayerName);

	// 4. Layer가 보유하고 있는 ParentGO 개수 로드
	size_t GOCount = 0;
	fread(&GOCount, sizeof(size_t), 1, _File);

	// 5. Layer GO 로드 (Child GO까지 진행)
	for (size_t i = 0; i < GOCount; ++i)
	{
		CGameObject* pParentGO = LoadGameObject(_File);
		_Layer->AddObject_Load(pParentGO, false);
	}
}

CGameObject* CLevelSaveLoad::LoadGameObject(FILE* _File)
{
	CGameObject* pGO = new CGameObject;

	// 6. GO Name 로드
	wstring strName;
	LoadWString(strName, _File);
	pGO->SetName(strName);

	// 7. GO LayerIdx 로드
	int LayerIdx = -1;
	fread(&LayerIdx, sizeof(int), 1, _File);
	pGO->SetLayerIdx(LayerIdx);

	// (Component 로드)
	COMPONENT_TYPE type = COMPONENT_TYPE::END;
	while (true)
	{
		// 8. Component Type 로드
		fread(&type, sizeof(UINT), 1, _File);

		if (COMPONENT_TYPE::END == type) // 10. Save한 컴포넌트 끝이 되면 while문 탈출.
			break;

		CComponent* pComponent = nullptr;
		switch (type)
		{
			case COMPONENT_TYPE::TRANSFORM:
				pComponent = new CTransform;
				break;
			case COMPONENT_TYPE::COLLIDER2D:
				pComponent = new CCollider2D;
				break;
			case COMPONENT_TYPE::ANIMATOR2D:
				pComponent = new CAnimator2D;
				break;
			case COMPONENT_TYPE::LIGHT2D:
				pComponent = new CLight2D;
				break;
			case COMPONENT_TYPE::CAMERA:
				pComponent = new CCamera;
				break;
			case COMPONENT_TYPE::MOVEMENT:
				pComponent = new CMovement;
				break;
			case COMPONENT_TYPE::STATEMACHINE:
				pComponent = new CStateMachine;
				break;
			case COMPONENT_TYPE::MESHRENDER:
				pComponent = new CMeshRender;
				break;
			case COMPONENT_TYPE::TILEMAP:
				pComponent = new CTileMap;
				break;
			case COMPONENT_TYPE::PARTICLESYSTEM:
				pComponent = new CParticleSystem;
				break;
			default:
				assert(nullptr);
				break;
		}

		//// 9. Component Name 로드
		//LoadWString(strName, _File);
		//pComponent->SetName(strName);

		// 9. 해당 Component 로드
		pGO->AddComponent(pComponent);
		pComponent->LoadFromFile(_File);
	}

	// (Script 저장)
	// 11. Script 개수 로드
	size_t scriptCount = 0;
	fread(&scriptCount, sizeof(size_t), 1, _File);

	// 12. Script Name을 로드, 그걸 기반으로 Script 생성, Script의 Load 할 것들 로드
	for (size_t i = 0; i < scriptCount; ++i)
	{
		wstring ScriptName;
		LoadWString(ScriptName, _File);
		CScript* pScript = CScriptMgr::GetScript(ScriptName);
		pGO->AddComponent(pScript);
		pScript->LoadFromFile(_File);
	}

	// (자식 GO 정보 로드 (재귀))
	// 13. 자식GO 개수 저장
	size_t childCount = 0;
	fread(&childCount, sizeof(size_t), 1, _File);

	// 14. 자식 GO 로드
	for (size_t i = 0; i < childCount; ++i)
	{
		CGameObject* pChild = LoadGameObject(_File);
		pGO->AddChild_Load(pChild);
	}

	return pGO;
}