#pragma once
#include "CAsset.h"

class CGameObject;

// void func(CGameObject*, File*)형식의 함수를 가리키는 포인터 타입을 PREFAB_SAVE_FUNC라고 칭함.
typedef void (*PREFAB_SAVE_FUNC)(CGameObject*, FILE*);
// CGameObject* func(FILE*) 형식의 함수를 가리키는 포인터 타입을 PREFAB_LOAD_FUNC라고 칭함.
typedef CGameObject* (*PREFAB_LOAD_FUNC)(FILE*);

class CPrefab :
    public CAsset
{
private:
    CGameObject* m_ProtoGO;

    static PREFAB_SAVE_FUNC    m_SaveFunc;
    static PREFAB_LOAD_FUNC    m_LoadFunc;

public:
    static void SetPrefabSaveFunc(PREFAB_SAVE_FUNC _func) { m_SaveFunc = _func; }
    static void SetPrefabLoadFunc(PREFAB_LOAD_FUNC _func) { m_LoadFunc = _func; }
public:
    CGameObject* Instantiate();

    virtual int Load(const wstring& _strFilePath);
    virtual int Save(const wstring& _strFilePath);

public:
    CLONE(CPrefab);
    CPrefab(bool _bEngine = false);
    CPrefab(CGameObject* _Proto);
    CPrefab(const CPrefab& _Other);
    ~CPrefab();
};

