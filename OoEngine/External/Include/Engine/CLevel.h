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

	// Name으로 레벨에 있는 GameObject를 찾아 반환하는 함수 - 제일 먼저 찾은 하나의 GO만 반환
	CGameObject* FindGOByName(const wstring& _Name);

	// Name으로 레벨에 있는 GameObject를 찾아 인자로 들어온 벡터에 반환하는 함수 - 동일 이름의 GO 모두 반환
	void FindGOByName(const wstring& _Name, vector<CGameObject*>& _vecObj);

	//CGameObject* FindGOByComponent(COMPONENT_TYPE _Type, const wstring& _Name);
	// 해당 컴포넌트가 있는 GO를 찾아 인자로 들어온 벡터에 반환하는 함수
	void FindGOByComponent(COMPONENT_TYPE _Type, vector<CGameObject*>& _vecObj);

	CLONE_DISABLE(CLevel)
public:
	CLevel();
	~CLevel();

	friend class CLevelMgr;
	friend class CTaskMgr;
};

