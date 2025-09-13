#pragma once
#include "ComponentUI.h"
class StateMachineUI :
    public ComponentUI
{
private:
    int startOffset;
    int nextItemWidth;

public:
    UINT OnSelectedFSM(DWORD_PTR _selected);
public:
    void render_tick() override;

public:
    StateMachineUI();
    ~StateMachineUI();
};

