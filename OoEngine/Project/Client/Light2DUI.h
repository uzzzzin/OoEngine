#pragma once
#include "ComponentUI.h"
class Light2DUI :
    public ComponentUI
{
private:
    float startOffset;
    int   windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    void render_tick() override;

public:
    Light2DUI();
    ~Light2DUI();
};

