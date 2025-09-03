#include "pch.h"
#include "CPrefab.h"

#include "CGameObject.h"
#include "CTransform.h"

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