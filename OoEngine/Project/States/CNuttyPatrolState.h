#pragma once
#include <Engine/CState.h>
class CNuttyPatrolState :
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
    CNuttyPatrolState();
    ~CNuttyPatrolState();
};

