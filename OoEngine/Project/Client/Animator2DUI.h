#pragma once
#include "ComponentUI.h"
class Animator2DUI :
    public ComponentUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    void render_tick() override;
public:
    Animator2DUI();
    ~Animator2DUI();
};

