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
    // 현재 애님 정보를 띄워주는 UI
    // Cur Anim Key, Cur Anim Frame Count, Anim Repeat 등
    // Cur Anim nullptr 분기처리를 위해 함수로 만듦
    void CurAnimUI();

    void render_tick() override;
public:
    Animator2DUI();
    ~Animator2DUI();
};

