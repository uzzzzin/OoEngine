#pragma once
#include "ComponentUI.h"
class ParticleSystemUI :
    public ComponentUI
{
private:

public:
    void render_tick() override;

public:
    ParticleSystemUI();
    ~ParticleSystemUI();
};

