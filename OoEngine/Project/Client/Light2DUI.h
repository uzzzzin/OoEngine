#pragma once
#include "ComponentUI.h"
class Light2DUI :
    public ComponentUI
{
private:
    float startOffset;
    float nextWidth;

public:
    void render_tick() override;

public:
    Light2DUI();
    ~Light2DUI();
};

