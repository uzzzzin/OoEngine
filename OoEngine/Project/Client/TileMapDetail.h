#pragma once
#include "TileMapEditorPanel.h"
class TileMapDetail :
    public TileMapEditorPanel
{
private:

public:
    virtual void render_tick() override;

public:
    TileMapDetail();
    ~TileMapDetail();
};