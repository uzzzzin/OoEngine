#pragma once
#include <Engine/CState.h>

class CHaikuDashState :
    public CState
{
private:
    float duration; // 얼마동안 대시가 진행되어야 하는지
    float accTime; // 현재 누적 대시 시간

    float m_DashLength; // 대시 거리
    float m_DashSpeed; // 대시 스피드

    Vec3 afterDashPos; // 대시 후 지정될 포지션

public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

public:
    CHaikuDashState();
    ~CHaikuDashState();
};

