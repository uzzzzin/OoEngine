#pragma once
#include <Engine/CScript.h>
class CNuttyScript :
    public CScript
{
private:
    float m_moveBoundary; // Nutty가 움직일 수 있는 허용 범위
    int m_moveDir; // 움직이는 방향 0:LEFT, 1:RIGHT
    float m_patrolRange; // 해당 범위 안으로 하이쿠가 들어오면 감지하는..
    float m_patrolSpeed; // 정찰 어슬렁 어슬렁 스피드

public:
    float GetMoveBoundary() { return m_moveBoundary; }
    int GetMoveDir() { return m_moveDir; }
    float GetPatrolRange() { return m_patrolRange; }
    float GetPatrolSpeed() { return m_patrolSpeed; }

public:
    virtual void begin() override;
    virtual void tick() override;

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

public:
    CLONE(CNuttyScript)
    CNuttyScript();
    ~CNuttyScript();
};

