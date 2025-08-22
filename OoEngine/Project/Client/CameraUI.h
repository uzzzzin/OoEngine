#pragma once
#include "ComponentUI.h"
class CameraUI :
    public ComponentUI
{
private:
    float startOffset;  // SameLine()에 들어갈..

public:
    void render_tick() override;

public:
    CameraUI();
    ~CameraUI();
};

