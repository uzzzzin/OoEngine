#pragma once
#include <Engine\CState.h>
class CTestNextState :
    public CState
{
public:
    virtual void finaltick() override;
    virtual void Enter() override;
    virtual void Exit() override;
public:
    CTestNextState();
    ~CTestNextState();
};

