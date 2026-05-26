#pragma once
#include <Engine/CState.h>
class CHaikuJumpRiseState :
    public CState
{
private:
    float m_duration; // 점프 지속시간
    float m_accTime;
    float m_jumpAccel; // 점프하면서 위로 미는 가속도
public:
    virtual void Enter() override;
    virtual void finaltick() override;
    virtual void Exit() override;

public:
    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

public:
    CHaikuJumpRiseState();
    ~CHaikuJumpRiseState();
};