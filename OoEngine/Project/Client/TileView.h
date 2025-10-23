#pragma once
#include "TileMapEditorPanel.h"
class TileView :
    public TileMapEditorPanel
{
private:
public:
    virtual void render_tick() override;

    TileView();
    ~TileView();
};

