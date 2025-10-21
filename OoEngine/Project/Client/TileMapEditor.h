#pragma once
#include "EditorUI.h"
class TileMapEditor :
    public EditorUI
{
public:
    virtual void render_tick() override;
public:
    TileMapEditor();
    ~TileMapEditor();
};

