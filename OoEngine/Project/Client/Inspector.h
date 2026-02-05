#pragma once
#include "EditorUI.h"

class CGameObject;
class ComponentUI;
class ScriptUI;

#include <Engine/CAsset.h>
class AssetUI;

class Inspector :
    public EditorUI
{
private:
    CGameObject*        m_TargetGO;
    ComponentUI*        m_arrComUI[(UINT)COMPONENT_TYPE::END];
    vector<ScriptUI*>   m_vecScriptUI;

    Ptr<CAsset>         m_TargetAsset;
    AssetUI*            m_arrAssetUI[(UINT)ASSET_TYPE::END];

public:
    void SetTargetGO(CGameObject* _GO); // ComponentUI에게 TargetGO를 세팅해줌.
    CGameObject* GetTargetGO() { return m_TargetGO; }

    bool ResizeScriptUI(int _Size);

    void SetTargetAsset(Ptr<CAsset> _Asset);
    Ptr<CAsset> GetTargetAsset() { return m_TargetAsset; }

    void LayerUI();
public:
    virtual void render_tick() override;

private:
    void CreateComponentUI();
    void CreateAssetUI();

public:
    Inspector();
    ~Inspector();
};

