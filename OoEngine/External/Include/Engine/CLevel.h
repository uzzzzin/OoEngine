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

	void AddObject(CGameObject* _Object, int _LayerNum, bool _bChildLayerMove = false);
	void AddObject(CGameObject* _Object, wstring _strLayerName, bool _bChildLayerMove = false);

	CLayer* GetLayer(int _LayerNum) { return m_arrLayers[_LayerNum]; }
	CLayer* GetLayer(const wstring& _strLayerName);

	CLONE_DISABLE(CLevel)
public:
	CLevel();
	~CLevel();

	friend class CLevelMgr;
};

