#pragma once
#include "CRenderComponent.h"
class CTileMap :
	public CRenderComponent
{
private:
	UINT	m_Column; // 가로 타일(Grid) 개수
	UINT	m_Row;	  // 세로 타일(Grid) 개수

	Ptr<CTexture> m_AtlasTex;	  // Tile Palette Atlas Texture

public:
	void SetGridSize(UINT _Column, UINT _Row);
	void SetAtlasTex(Ptr<CTexture> _atlasTex);

public:
	virtual void UpdateData() override;
	virtual void finaltick() override;
	virtual void render() override;

public:
	CTileMap();
	~CTileMap();
};

