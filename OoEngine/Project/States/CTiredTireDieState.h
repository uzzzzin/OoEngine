#pragma once
#include <Engine/CState.h>
class CTiredTireDieState :
    public CState
{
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

