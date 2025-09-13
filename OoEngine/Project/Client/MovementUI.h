#pragma once
#include "ComponentUI.h"
class MovementUI :
    public ComponentUI
{
private:
    int startOffset;
    int nextItemWidth;

public:
    void render_tick() override;

public:
    MovementUI();
    ~MovementUI();
};

