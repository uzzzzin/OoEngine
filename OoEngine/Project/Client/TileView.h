#pragma once
#include "EditorUI.h"
class TileView :
    public EditorUI
{
private:
public:
    virtual void render_tick() override;

    TileView();
    ~TileView();
};

