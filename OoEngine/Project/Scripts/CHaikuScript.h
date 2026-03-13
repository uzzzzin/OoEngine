#pragma once
#include <Engine/CScript.h>
class CHaikuScript :
    public CScript
{
private:
    int     m_curWalkDir; // 1 = 오른쪽, 2 = 왼쪽

    vector<CGameObject*>    m_vecGrounds; // 밟고 있는 플랫폼 관리 벡터
    int                     m_OverlapGroundCount; // 밟고 있는 플랫폼 개수

    bool                    m_bAttacking; // 지금 현재 공격중인가요?

public:
    int GetCurWalkDir() { return m_curWalkDir; }

    bool GetAttacking() { return m_bAttacking; }
    void SetAttacking(bool _bAttacking) { m_bAttacking = _bAttacking; }

    void AddOverlapGround(CGameObject* _pObejct); // 충돌중인 플랫폼 개수 추가
    void SubOverlapGround(CGameObject* _pObejct); // 충돌중인 플랫폼 개수 감소
    int GetOverlapGroundCount() { return m_OverlapGroundCount; }

private:
    virtual void tick() override;
    virtual void begin() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);
public:
    CLONE(CHaikuScript)
    CHaikuScript();
    ~CHaikuScript();
};

