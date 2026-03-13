#pragma once
#include <Engine/CState.h>
class CHaikuIdleAttackState :
    public CState
{
private:
    int m_AttackAnimIdx; // 현재 Attack Anim Number 

    float duration; // 얼마동안 애님이 진행되어야 하는지
    float accTime; // 현재 누적 애님 시간

private:
    void AddAttackAnimIdx();
public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CHaikuIdleAttackState();
    ~CHaikuIdleAttackState();
};

