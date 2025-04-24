#pragma once
#include "CScript.h"
class CMissileScript :
    public CScript
{
private:
    float   m_Speed;

public:
    virtual void tick() override;
    virtual void begin() override;

public:
    CMissileScript();
    ~CMissileScript();
};

