#pragma once
#include "AssetUI.h"
class MeshUI :
    public AssetUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    virtual void render_tick() override;

public:
    MeshUI();
    ~MeshUI();
};

