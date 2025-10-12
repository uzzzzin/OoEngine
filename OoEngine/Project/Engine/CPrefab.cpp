#include "pch.h"
#include "CPrefab.h"

#include "CGameObject.h"
#include "CTransform.h"

PREFAB_SAVE_FUNC CPrefab::m_SaveFunc = nullptr;
PREFAB_LOAD_FUNC CPrefab::m_LoadFunc = nullptr;

CPrefab::CPrefab(bool _bEngine)
	: CAsset(ASSET_TYPE::PREFAB, _bEngine)
	, m_ProtoGO(nullptr)
{
}

CPrefab::CPrefab(CGameObject* _Proto)
	: CAsset(ASSET_TYPE::PREFAB, false)
	, m_ProtoGO(_Proto)
{
	m_ProtoGO->Transform()->SetRelativePos(Vec3(0.f, 0.f, 0.f));
}

CPrefab::CPrefab(const CPrefab& _Other)
	: CAsset(_Other)
	, m_ProtoGO(nullptr)
{
	m_ProtoGO = _Other.m_ProtoGO->Clone();
	m_ProtoGO->Transform()->SetRelativePos(Vec3(0.f, 0.f, 0.f));
}

CPrefab::~CPrefab()
{
	if (nullptr != m_ProtoGO)
		delete m_ProtoGO;
}

CGameObject* CPrefab::Instantiate()
{
	return m_ProtoGO->Clone();
}

// ==============================
// Prefab SaveLoad
// - GameObject의 SaveLoad 함수는 Client에 구현되어있음.
// - Client에서 GO SaveLoad 함수 포인터를 Prefab이 알 수 있도록 세팅해둠. (SetPrefabSaveLoadFunc())
// - Prefab SaveLoad에서는 그 함수 포인터를 호출함.
// ==============================

int CPrefab::Save(const wstring& _strFilePath)
{
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"wb");
	
	assert(pFile);

	// 인자로 들어온 경로에 해당하는 파일에 m_ProtoGO를 저장
	// (미리 GameObject를 저장하는 함수를 등록해둔 상태)
	m_SaveFunc(m_ProtoGO, pFile);

	fclose(pFile);
	return S_OK;
}

int CPrefab::Load(const wstring& _strFilePath)
{
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"rb");
	
	assert(pFile);

	// 인자로 들어온 경로에 해당하는 파일을 열어 m_ProtoGO에 로드
	// (미리 GameObject를 파일로부터 로드하는 함수를 등록해둔 상태)
	m_ProtoGO = m_LoadFunc(pFile);

	fclose(pFile);
	return S_OK;
}