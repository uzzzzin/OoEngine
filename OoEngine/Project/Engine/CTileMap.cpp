#include "pch.h"
#include "CTileMap.h"

#include "CAssetMgr.h"
#include "components.h"

CTileMap::CTileMap()
	: CRenderComponent(COMPONENT_TYPE::TILEMAP)
	, m_Column(1)
	, m_Row(1)
{
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"TileMapMtrl"));
}

CTileMap::~CTileMap()
{
}

void CTileMap::SetGridSize(UINT _Column, UINT _Row)
{
	m_Column = _Column;
	m_Row = _Row;
}

void CTileMap::SetAtlasTex(Ptr<CTexture> _atlasTex)
{
	m_AtlasTex = _atlasTex;
	GetMaterial()->SetTexParam(TEX_0, m_AtlasTex);
}

void CTileMap::UpdateData()
{
	Transform()->UpdateData(); // 위치 정보 업데이트

	GetMaterial()->UpdateData(); // 재질 정보 업데이트
}

void CTileMap::finaltick()
{
}

void CTileMap::render()
{
	UpdateData();

	GetMesh()->render();
}