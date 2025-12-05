#pragma once
#include "ComponentUI.h"
class Animator2DUI :
    public ComponentUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X 길이

    wstring clickedAnimListKey; // Anim List에서 클릭한 Anim Key

public:
    void render_tick() override;
public:
    Animator2DUI();
    ~Animator2DUI();
};

