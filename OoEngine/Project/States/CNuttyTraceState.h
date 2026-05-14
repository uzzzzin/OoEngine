#pragma once
#include <Engine/CState.h>

class CNuttyTraceState :
    public CState
{
private:
    CGameObject* m_targetGO;

public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CNuttyTraceState();
    ~CNuttyTraceState();
};

