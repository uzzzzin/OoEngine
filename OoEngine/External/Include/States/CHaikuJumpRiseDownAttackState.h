#pragma once
#include <Engine/CState.h>

class CHaikuJumpRiseDownAttackState :
    public CState
{
private:
    float m_accTime; // State 시작 후 누적 시간
    float m_duration; // Anim의 지속 시간
    float m_jumpAccel; // 점프하면서 위로 미는 가속도

public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;
public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CHaikuJumpRiseDownAttackState();
    ~CHaikuJumpRiseDownAttackState();
};

