#include "pch.h"
#include "CTileMap.h"
#include "CStructuredBuffer.h"
#include "CAssetMgr.h"
#include "CRenderMgr.h"
#include "components.h"

CTileMap::CTileMap()
	: CRenderComponent(COMPONENT_TYPE::TILEMAP)
	, m_Column(1)
	, m_Row(1)
	, m_TileSize(32.f,32.f)
{
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"RectMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"TileMapMtrl"));

	m_TileMapBuffer = new CStructuredBuffer;
	m_TileMapBuffer->SetAllowCPUAccess(true);
}

CTileMap::CTileMap(const CTileMap& _Other)
	: CRenderComponent(_Other)
	, m_Column(_Other.m_Column)
	, m_Row(_Other.m_Row)
	, m_TileSize(_Other.m_TileSize)
	, m_AtlasTex(_Other.m_AtlasTex)
	, m_AtlasMaxColumn(_Other.m_AtlasMaxColumn)
	, m_AtlasMaxRow(_Other.m_AtlasMaxRow)
	, m_AtlasTileSize(_Other.m_AtlasTileSize)
	, m_AtlasResolution(m_AtlasResolution)
	, m_vecTileInfo(m_vecTileInfo)
	, m_TileMapBuffer(nullptr)
{
	// m_TileMapBuffer = new CStructuredBuffer(*_Other.m_TileMapBuffer);
	m_TileMapBuffer = new CStructuredBuffer;
	m_TileMapBuffer->Create(sizeof(tTileInfo), m_vecTileInfo.size(), SB_TYPE::READ_ONLY, true, m_vecTileInfo.data());
}

CTileMap::~CTileMap()
{
	delete m_TileMapBuffer;
}

void CTileMap::SetGridCount(UINT _Column, UINT _Row)
{
	m_Column = _Column;
	m_Row = _Row;

	// 그리드 개수가 바뀌면 크기도 바뀌어야 하므로 다시 세팅
	Transform()->SetRelativeScale(Vec3(m_Column * m_TileSize.x, m_Row * m_TileSize.y, 1.f));

	m_vecTileInfo.clear();
	m_vecTileInfo.resize(m_Column * m_Row);

	////! TileMap StructuredBuffer Test
	//for (int i = 0; i < m_vecTileInfo.size(); ++i)
	//{
	//	m_vecTileInfo[i].renderTileIdx = i % (m_AtlasMaxRow * m_AtlasMaxColumn);
	//}

	GetMaterial()->SetScalarParam(VEC2_2, Vec2(m_Column, m_Row));
}

void CTileMap::SetTileSize(Vec2 _CellSize)
{
	m_TileSize = _CellSize;

	// 렌더될 타일의 한 칸 크기 * 각각 Column, Row --> 타일맵 GO의 전체 크기
	Transform()->SetRelativeScale(Vec3(m_Column* m_TileSize.x, m_Row* m_TileSize.y, 1.f ));
}

void CTileMap::SetAtlasTex(Ptr<CTexture> _atlasTex)
{
	m_AtlasTex = _atlasTex;

	if(nullptr != m_AtlasTex)
	{
		m_AtlasResolution = Vec2(m_AtlasTex->GetWidth(), m_AtlasTex->GetHeight()); // 해상도 세팅
		m_AtlasTileSize = m_AtlasResolution; // 기본으로 Max Column, Row를 ( 1,1 ) 로 세팅하기 위함
	}
}

void CTileMap::SetAtlasTileSize(Vec2 _CellSize)
{
	assert(m_AtlasTex.Get());

	m_AtlasTileSize = _CellSize;

	// 아틀라스의 실제 크기(해상도)에서 아틀라스에서의 각 타일 한 칸의 크기(해상도 기준)를 나누어
	// 아틀라스에서의 가로, 세로 타일 개수를 알아내요.
	m_AtlasMaxColumn = m_AtlasTex->GetWidth() / m_AtlasTileSize.x;
	m_AtlasMaxRow = m_AtlasTex->GetHeight() / m_AtlasTileSize.y;
}


void CTileMap::UpdateData()
{
	Transform()->UpdateData(); // 위치 정보 업데이트

	GetMaterial()->SetScalarParam(INT_2, 0); //! Test Parameter, 타일 텍스처의 몇번째 조각을 가져올건지(인덱스)

	GetMaterial()->UpdateData(); // 재질 정보 업데이트

	GetMaterial()->SetTexParam(TEX_0, m_AtlasTex);
	GetMaterial()->SetScalarParam(VEC2_0, m_AtlasResolution);
	GetMaterial()->SetScalarParam(VEC2_1, m_AtlasTileSize);
	GetMaterial()->SetScalarParam(INT_0, m_AtlasMaxColumn);
	GetMaterial()->SetScalarParam(INT_1, m_AtlasMaxRow);


	// 초기 세팅을 위한 Create
	// 초기에는 ElementSize가 세팅이 안 되어 있기 때문에 직접 Create 필요
	if (m_TileMapBuffer->GetElementCount() < m_vecTileInfo.size())
		m_TileMapBuffer->Create(sizeof(tTileInfo), m_vecTileInfo.size(), SB_TYPE::READ_ONLY, true, m_vecTileInfo.data());
	else
		m_TileMapBuffer->SetData(m_vecTileInfo.data(), m_vecTileInfo.size());
	m_TileMapBuffer->UpdateData(15);
}

void CTileMap::finaltick()
{
	if (CRenderMgr::GetInst()->IsDebugOption()) // 디버그 모드 활성화 상태
	{
		//TODO 추후, 그리드 모양으로 디버그 모양 바꾸기
		GamePlayStatic::DrawDebugCross(Transform()->GetWorldPos(), 20.f, Vec3(1.f, 0.f, 1.f), true);
	}
}

void CTileMap::render()
{
	UpdateData();

	GetMesh()->render();
}

void CTileMap::SaveToFile(FILE* _File)
{
	// 0. Mesh, Mtrl 저장
	CRenderComponent::SaveToFile(_File);

	// 1. 타일 개수, 타일 한 칸 크기 저장
	fwrite(&m_Row, sizeof(UINT), 1, _File);
	fwrite(&m_Column, sizeof(UINT), 1, _File);
	fwrite(&m_TileSize, sizeof(Vec2), 1, _File);

	// 2. Atlas 텍스쳐, Atlas에서의 타일 한 칸의 크기 저장
	SaveAssetRef(m_AtlasTex, _File);
	fwrite(&m_AtlasTileSize, sizeof(Vec2), 1, _File);

	// 3. TileInfo 개수 저장
	size_t size = m_vecTileInfo.size();
	fwrite(&size, sizeof(size_t), 1, _File);

	// 4. TileInfo 저장
	for (size_t i = 0; i < m_vecTileInfo.size(); ++i)
	{
		fwrite(&m_vecTileInfo[i], sizeof(tTileInfo), 1, _File);
	}
}

void CTileMap::LoadFromFile(FILE* _File)
{
	// 0. Mesh, Mtrl 로드
	CRenderComponent::LoadFromFile(_File);

	// 1. 타일 개수, 타일 한 칸 크기 로드
	fread(&m_Row, sizeof(UINT), 1, _File);
	fread(&m_Column, sizeof(UINT), 1, _File);
	fread(&m_TileSize, sizeof(Vec2), 1, _File);

	// 2. Atlas 텍스쳐, Atlas에서의 타일 한 칸의 크기 로드
	LoadAssetRef(m_AtlasTex, _File);
	SetAtlasTex(m_AtlasTex);
	fread(&m_AtlasTileSize, sizeof(Vec2), 1, _File);
	SetAtlasTileSize(m_AtlasTileSize);
	SetGridCount(m_Column, m_Row);

	// 3. TileInfo 개수 로드
	size_t size = 0;
	fread(&size, sizeof(size_t), 1, _File);

	// 4. TileInfo 로드
	for (size_t i = 0; i < size; ++i)
	{
		tTileInfo info = {};
		fread(&info, sizeof(tTileInfo), 1, _File);
		m_vecTileInfo.push_back(info);
	}
}
