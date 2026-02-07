#pragma once
#include <Engine/CScript.h>
class CHaikuScript :
    public CScript
{
private:
    float m_speed;

    vector<CGameObject*>    m_vecGrounds;
    int                     m_OverlapGroundCount;
public:
    void AddOverlapGround(CGameObject* _pObejct); // 충돌중인 땅 추가
    void SubOverlapGround(CGameObject* _pObejct); // 충돌중인 땅 감소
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

