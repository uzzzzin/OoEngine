#pragma once
#include <Engine/CState.h>
class CTiredTireDieState :
    public CState
{
private:
    float m_accTime;
    float m_dieDelayTime;

public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CTiredTireDieState();
    ~CTiredTireDieState();
};

