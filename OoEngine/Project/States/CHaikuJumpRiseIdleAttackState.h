#pragma once
#include <Engine/CState.h>

class CHaikuJumpRiseIdleAttackState :
    public CState
{
private:
    float m_accTime;
    float m_duration; // Haiku Anim 누적 시간 == 해당 시간 동안만 State가 지속됨.
    float m_jumpAccel; // 점프하면서 위로 미는 가속도
public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;
public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}
public:
    CHaikuJumpRiseIdleAttackState();
    ~CHaikuJumpRiseIdleAttackState();
};

