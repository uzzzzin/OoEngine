#pragma once
#include "ComponentUI.h"
class ParticleSystemUI :
    public ComponentUI
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X ±Ê¿Ã

public:
    void render_tick() override;

public:
    ParticleSystemUI();
    ~ParticleSystemUI();
};

