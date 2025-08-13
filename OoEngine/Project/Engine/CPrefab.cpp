#include "pch.h"
#include "CPrefab.h"

#include "CGameObject.h"

CPrefab::CPrefab()
	: CAsset(ASSET_TYPE::PREFAB)
	, m_ProtoGO(nullptr)
{
}

CPrefab::~CPrefab()
{
	if (nullptr != m_ProtoGO)
		delete m_ProtoGO;
}
