#pragma once
#include "EditorUI.h"
class TileMapDetail :
    public EditorUI
{
private:

public:
    virtual void render_tick() override;

public:
    TileMapDetail();
    ~TileMapDetail();
};

