#include "pch.h"
#include "CLevelSaveLoad.h"

#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>

void CLevelSaveLoad::SaveLevel(CLevel* _Level, const wstring& _FilePath)
{
	FILE* pFile = nullptr;

	_wfopen_s(&pFile, _FilePath.c_str(), L"wb");

	if (nullptr == pFile)
	{
		wstring msg = _FilePath;
		msg += L"\n레벨 저장에 실패했습니다.";
		MessageBox(nullptr, msg.c_str(), L"File Save Failed", MB_OK);
		return;
	}

	// 1. Level Name 저장
	SaveWString(_Level->GetName(), pFile);

	// 2. Level Layer 저장
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		SaveLayer(_Level->GetLayer(i), pFile);
	}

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
	//// 6. GO Name 저장
	//SaveWString(_GO->GetName(), _File);

	//// 7. GO LayerIdx 저장
	//int LayerIdx = _GO->GetLayerIdx();
	//fwrite(&LayerIdx, sizeof(int), 1, _File);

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

	_wfopen_s(&pFile, _FilePath.c_str(), L"rb");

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
	return nullptr;
}
