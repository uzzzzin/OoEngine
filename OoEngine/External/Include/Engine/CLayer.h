#pragma once
#include "CEntity.h"

class CGameObject;

class CLayer :
    public CEntity
{
private:
    int                     m_iLayerNum;

    vector<CGameObject*>    m_vecParentGO; // 레이어 소속의 GO중, 부모 GO들
    vector<CGameObject*>    m_vecLayerGO;  // 레이어 소속의 모든 GO들

private:
    void begin();
    void tick();
    void finaltick();

public:
    void RemoveGOInLayer(CGameObject* _Object); // 특정 오브젝트를 레이어에서 제거하고 무소속으로

    // 해당 레이어의 GO 관리를 위해 매 finaltick마다 GO들은 레이어에 본인을 등록한다.
    void RegisterGameObject(CGameObject* _Object) { m_vecLayerGO.push_back(_Object); }

    void AddObject_Load(CGameObject* _Object, bool _bMove);

private:
    void AddObject(CGameObject* _Object, bool _bChildLayerMove = false);

public:
    int GetLayerNum() { return m_iLayerNum; }
    const vector<CGameObject*>& GetParentObjects() { return  m_vecParentGO; }
    const vector<CGameObject*>& GetLayerObjects() { return m_vecLayerGO; }

    CLONE_DISABLE(CLayer)
public:
    CLayer();
    ~CLayer();

    friend class CLevel;
};

