#pragma once
#include "ComponentUI.h"
class TileMapUI :
    public ComponentUI
{
private:

public:
    void render_tick() override;

public:
    TileMapUI();
    ~TileMapUI();
};

