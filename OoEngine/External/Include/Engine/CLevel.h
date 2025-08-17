#pragma once
#include "CEntity.h"

class CLayer;
class CGameObject;

class CLevel :
    public CEntity
{
private:
	CLayer*			m_arrLayers[LAYER_MAX];
	LEVEL_STATE		m_State;

private:
	void clear();

private:
	void ChangeState(LEVEL_STATE _NextState);

public:
	void begin();
	void tick();
	void finaltick();

	void AddObject(CGameObject* _Object, int _LayerNum, bool _bChildLayerMove = false);
	void AddObject(CGameObject* _Object, wstring _strLayerName, bool _bChildLayerMove = false);

	CLayer* GetLayer(int _LayerNum) { return m_arrLayers[_LayerNum]; }
	CLayer* GetLayer(const wstring& _strLayerName);

	LEVEL_STATE GetState() { return m_State; }

	CGameObject* FindGOByName(const wstring& _Name);

	CLONE_DISABLE(CLevel)
public:
	CLevel();
	~CLevel();

	friend class CLevelMgr;
	friend class CTaskMgr;
};

