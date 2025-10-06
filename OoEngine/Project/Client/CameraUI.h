#pragma once
#include "ComponentUI.h"
class CameraUI :
    public ComponentUI
{
private:
    float   startOffset;  // SameLine()에 들어갈..
    int     windowFullSizeX; // Full UI X 길이

public:
    void render_tick() override;

public:
    CameraUI();
    ~CameraUI();
};

