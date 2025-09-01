#pragma once
#include "EditorUI.h"

#include <Engine/CAsset.h>;

class AssetUI :
    public EditorUI
{
private:
    Ptr<CAsset>         m_TargetAsset;
    const ASSET_TYPE    m_Type;

public:
    void SetTarget(Ptr<CAsset> _TargetAsset);
    Ptr<CAsset> GetTarget() { return m_TargetAsset; }

    ASSET_TYPE GetAssetType() { return m_Type; }

    // Target이 변경되고 실행되는 가상함수
    virtual void OnTargetChanged() {};

public:
    virtual void render_tick() = 0;

public:
    AssetUI(const string& _Title, const string& _ID, ASSET_TYPE _Type);
    ~AssetUI();
};

