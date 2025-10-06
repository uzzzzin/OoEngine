#pragma once
#include "ComponentUI.h"
class Collider2DUI :
    public ComponentUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    void render_tick() override;

public:
    Collider2DUI();
    ~Collider2DUI();
};

