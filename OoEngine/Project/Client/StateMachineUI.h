#pragma once
#include "ComponentUI.h"
class StateMachineUI :
    public ComponentUI
{
private:

public:
    void render_tick() override;

public:
    StateMachineUI();
    ~StateMachineUI();
};

