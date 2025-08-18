#pragma once
#include "ComponentUI.h"
class Animator2DUI :
    public ComponentUI
{
private:

public:
    void render_tick() override;
public:
    Animator2DUI();
    ~Animator2DUI();
};

