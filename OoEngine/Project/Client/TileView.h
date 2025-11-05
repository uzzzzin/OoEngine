#pragma once
#include "TileMapEditorPanel.h"
class TileView :
    public TileMapEditorPanel
{
private:
public:
    virtual void render_tick() override;
    virtual void DeActivate() override;

    TileView();
    ~TileView();
};

