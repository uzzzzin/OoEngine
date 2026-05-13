#pragma once
#include <Engine/CState.h>

class CNuttyDetectState :
    public CState
{
private:
    float m_duration; // 애니메이션 총 재생 시간 
    float m_accTime;  // 누적 애니메이션 재생 시간

public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CNuttyDetectState();
    ~CNuttyDetectState();
};

