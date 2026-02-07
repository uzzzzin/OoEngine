#pragma once
#include <Engine/CState.h>

class CHaikuIdleState :
    public CState
{
public:
    virtual void finaltick() override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

public:
    CHaikuIdleState();
    ~CHaikuIdleState();
};

