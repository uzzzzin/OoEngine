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

	// TileMapEditor용
	Ptr<CTexture> m_CapturedTex; // Editor에서 볼, 현재 타일맵 객체 자신을 그릴 목적지 텍스쳐
	Vec2		  m_CapturedTexMaxResolution; // 그 텍스쳐의 해상도 최대값
	bool		  m_bCapture; // this를 캡쳐할건지 말지

	vector<tTileInfo>			m_vecTileInfo;
	class CStructuredBuffer*	m_TileMapBuffer;

public:
	void SetGridCount(UINT _Column, UINT _Row); // 총 몇 칸의 그리드를 만들건지 (초기 세팅 필요함)
	void SetTileSize(Vec2 _TileSize); // 한 칸의 크기느 어떻게 설정할건지 (초기 세팅 필요함)

	void SetAtlasTex(Ptr<CTexture> _atlasTex); // (초기 세팅 필요함)
	void SetAtlasTileSize(Vec2 _CellSize); // (초기 세팅 필요함)

	void SetTileMapCapture(bool _b) { m_bCapture = _b; }

	Vec2 GetGridCount() { return Vec2(m_Column, m_Row); } // 몇 칸의 그리드..?
	Vec2 GetTileSize() { return m_TileSize; } // 그리드 한 칸의 크기

	Ptr<CTexture> GetAtlasTex() { return m_AtlasTex; }
	Vec2 GetAtlasGridCount() { return Vec2(m_AtlasMaxColumn, m_AtlasMaxRow); } // 아틀라스에서의 칸 그리드 개수
	Vec2 GetAtlasTileSize() { return m_AtlasTileSize; } // 아틀라스에서 한 칸에 사이즈를 얼마나 잡아 쓸건지

	Ptr<CTexture> GetCapturedTex() { return m_CapturedTex; }
	
	void PaintTileIdx(int _Row, int _Col, int _AtlasTexIdx); // 해당 타일에 아틀라스 인덱스를 박아 넣어 색칠하는 함수

private:
	void CaptureToTexture(); // 현재 this를 캡쳐해서 텍스쳐로 만듦
	void CheckCaptureTexture(); // 위 행동을 수행하기 전에 준비해야 할 것들을 하는 함수

public:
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

