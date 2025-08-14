#pragma once
#include <Engine/CScript.h>
class CMissileScript :
    public CScript
{
private:
    float   m_Speed;

    float m_accTime;
    float m_time;

public:
    virtual void tick() override;
    virtual void begin() override;

public:
    CLONE(CMissileScript)
    CMissileScript();
    ~CMissileScript();
};

