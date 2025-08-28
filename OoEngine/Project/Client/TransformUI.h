#pragma once
#include "ComponentUI.h"
class TransformUI :
    public ComponentUI
{
private:
    int startOffset;

public:
    void render_tick() override;

public:
    TransformUI();
    ~TransformUI();
};

