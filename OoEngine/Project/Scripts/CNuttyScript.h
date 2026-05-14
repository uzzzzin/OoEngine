#pragma once
#include <Engine/CScript.h>
class CNuttyScript :
    public CScript
{
private:
    Vec3  m_spawnPos;  // 맨 처음 nutty가 스폰되는 위치 == 에디터 상에서 세팅된 초기 위치값
    float m_moveBoundaryX; // 절댓값!!!!! SpawnPos를 기준으로 Nutty가 움직일 수 있는 허용 범위
    int   m_moveDir; // 움직이는 방향 2:LEFT, 1:RIGHT
    Vec2 m_patrolRange; // 절댓값!!!! 해당 범위 안으로 하이쿠가 들어오면 감지하는..

    bool m_bDetectCool; //
    float m_detectCooldown; // Trace State 였다가 Patrol로 바뀔 때 다시 Detect 하게 되는.. 쿨타임 시간
    float m_detectCoolAccTime; // 흐른 시간

    int m_curHP; // 체력. 
    int m_maxHP; // 원래 설정 체력값.

public:
    Vec3 GetSpawnPos() { return m_spawnPos; }
    float GetMoveBoundaryX() { return m_moveBoundaryX; }
    int GetMoveDir() { return m_moveDir; }
    Vec2 GetPatrolRange() { return m_patrolRange; }

    void ChangeMoveDir(){ m_moveDir = (m_moveDir == 1) ? 2 : 1;} // 방향 변경 1 <-> 2
    void SetMoveDir(int _dir) { m_moveDir = _dir; }

    void ResetDetectCooltime() { m_detectCoolAccTime = 0.f; }
    void SetDetectCool(bool _b) { m_bDetectCool = _b; }
    bool GetDetectCool() { return m_bDetectCool; }

    void TakeDamage(); // 하이쿠한테 맞아서 HP 깎이다가 죽도록 하는 함수

public:
    virtual void begin() override;
    virtual void tick() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

public:
    CLONE(CNuttyScript)
    CNuttyScript();
    ~CNuttyScript();
};

