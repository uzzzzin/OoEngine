#pragma once
#include "ComponentUI.h"
class TransformUI :
    public ComponentUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    void render_tick() override;

public:
    TransformUI();
    ~TransformUI();
};

