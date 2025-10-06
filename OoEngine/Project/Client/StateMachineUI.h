#pragma once
#include "ComponentUI.h"
class StateMachineUI :
    public ComponentUI
{
private:
    int startOffset;
    //int nextItemWidth; // Full UI X 길이 - 엔진offset - startOffset
    int windowFullSizeX;

    string curStateKey;
    vector<string> stateLogs; // State 변화 기록

public:
    UINT OnSelectedFSM(DWORD_PTR _selected);
public:
    void render_tick() override;

public:
    StateMachineUI();
    ~StateMachineUI();
};

