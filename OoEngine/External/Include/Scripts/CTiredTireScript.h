#pragma once
#include <Engine/CScript.h>
class CTiredTireScript :
    public CScript
{
private:
    float originGravityAccel; // 원본 gravity accel
    float gravityAccelScale; // 원래 gravity accel 에서 적용할 scale
    float yBaseVelocity; // 기준이 될 Y축의 Velocity 고정값

private:
    virtual void tick() override;
    virtual void begin() override;

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider);

    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

    CLONE(CTiredTireScript)
public:
    CTiredTireScript();
    ~CTiredTireScript();
};

