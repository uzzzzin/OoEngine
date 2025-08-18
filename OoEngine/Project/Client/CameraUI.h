#pragma once
#include "ComponentUI.h"
class CameraUI :
    public ComponentUI
{
private:

public:
    void render_tick() override;

public:
    CameraUI();
    ~CameraUI();
};

