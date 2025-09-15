#pragma once
#include "CRenderComponent.h"
class CTileMap :
	public CRenderComponent
{
private:
	UINT	m_Column; // 가로 타일(Grid) 개수
	UINT	m_Row;	  // 세로 타일(Grid) 개수
	Vec2	m_TileSize; // 렌더될 GO의 각 타일 한 칸의 크기

	Ptr<CTexture> m_AtlasTex;		 // 팔레트가 될 타일 아틀라스 텍스처
	UINT		  m_AtlasMaxColumn;	 // 아틀라스에서의 가로 타일 개수
	UINT		  m_AtlasMaxRow;	 // 아틀라스에서의 세로 타일 개수
	Vec2		  m_AtlasTileSize;	 // 아틀라스에서의 각 타일 한 칸의 크기
	Vec2		  m_AtlasResolution; // 아틀라스의 크기 해상도 정보

	vector<tTileInfo>			m_vecTileInfo;
	class CStructuredBuffer*	m_TileMapBuffer;

public:
	void SetGridCount(UINT _Column, UINT _Row); // 총 몇 칸의 그리드를 만들건지 (초기 세팅 필요함)
	void SetTileSize(Vec2 _TileSize); // 한 칸의 크기느 어떻게 설정할건지 (초기 세팅 필요함)

	void SetAtlasTex(Ptr<CTexture> _atlasTex); // (초기 세팅 필요함)
	void SetAtlasTileSize(Vec2 _CellSize); // (초기 세팅 필요함)

public:
	virtual void begin() override;
	virtual void UpdateData() override;
	virtual void finaltick() override;
	virtual void render() override;

	virtual void SaveToFile(FILE* _File) override;
	virtual void LoadFromFile(FILE* _File) override;

public:
	CLONE(CTileMap)
	CTileMap();
	CTileMap(const CTileMap& _Other);
	~CTileMap();
};

