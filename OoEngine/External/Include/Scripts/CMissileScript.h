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

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

    CLONE(CMissileScript)
public:
    CMissileScript();
    ~CMissileScript();
};

