#pragma once
#include <Engine/CScript.h>
class CPlayerScript :
    public CScript
{
private:
    float           m_Speed;
    Vec3            m_TestParameter;
    Ptr<CTexture>   m_TestTexture;

    CGameObject* target;

    Ptr<CPrefab>    m_ParticlePrefab;
    Ptr<CPrefab>    m_MissilePrefab;

public:
    void SetTarget(CGameObject* _target)
    {
        target = _target;
    }

public:
    virtual void tick() override;
    virtual void begin() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);
public:
    CLONE(CPlayerScript)
    CPlayerScript();
    ~CPlayerScript();
};

