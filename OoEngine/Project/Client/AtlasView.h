#pragma once
#include "TileMapEditorPanel.h"
class AtlasView :
    public TileMapEditorPanel
{
private:

public:
    virtual void render_tick() override;

public:
    AtlasView();
    ~AtlasView();
};

