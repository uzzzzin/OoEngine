#pragma once
#include "EditorUI.h"

class CGameObject;
class ComponentUI;

#include <Engine/CAsset.h>
class AssetUI;

class Inspector :
    public EditorUI
{
private:
    CGameObject*    m_TargetGO;
    ComponentUI*    m_arrComUI[(UINT)COMPONENT_TYPE::END];

    Ptr<CAsset>     m_TargetAsset;
    AssetUI*        m_arrAssetUI[(UINT)ASSET_TYPE::END];

public:
    void SetTargetGO(CGameObject* _GO); // ComponentUI에게 TargetGO를 세팅해줌.
    CGameObject* GetTargetGO() { return m_TargetGO; }

    void SetTargetAsset(Ptr<CAsset> _Asset);
    Ptr<CAsset> GetTargetAsset() { return m_TargetAsset; }

public:
    virtual void render_tick() override;

private:
    void CreateComponentUI();
    void CreateAssetUI();

public:
    Inspector();
    ~Inspector();
};

