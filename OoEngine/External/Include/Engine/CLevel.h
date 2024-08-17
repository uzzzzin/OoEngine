#pragma once
#include "CEntity.h"

class CLayer;
class CGameObject;

class CLevel :
    public CEntity
{
private:
	CLayer* m_arrLayers[LAYER_MAX];

private:
	void clear();

public:
	void begin();
	void tick();
	void finaltick();
	void render();

	void AddObject(CGameObject* _Object, int _LayerNum, bool _bChildLayerMove = true);
	CLayer* GetLayer(int _LayerNum) { return m_arrLayers[_LayerNum]; }

public:
	CLevel();
	~CLevel();

	friend class CLevelMgr;
};

