#pragma once
#include <Engine/CScript.h>
class CTiredTireScript :
    public CScript
{
private:
    float originGravityAccel; // 원본 gravity accel
    float gravityAccelScale; // 원래 gravity accel 에서 적용할 scale
    float yBaseVelocity; // 기준이 될 Y축의 Velocity 고정값

    int m_curHP; // 체력. 
    int m_maxHP; // 원래 설정 체력값.

public:
    void TakeDamage(); // 하이쿠한테 맞아서 HP 깎이다가 죽도록 하는 함수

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

