#pragma once
#include "CComponent.h"

enum class COLLIDER2D_TYPE
{
    RECT,
    CIRCLE,
};

class CCollider2D :
    public CComponent
{
private:
    COLLIDER2D_TYPE m_Type;
    int             m_CollisionCount;   // 다른 충돌체들과 충돌중인 횟수

    bool            m_bAbsolute; // Owner의 Scale에 영향을 받을지 말지, 받으면 false
    Vec3            m_vOffsetPos;
    Vec3            m_vOffsetScale;

    Matrix          m_matColWorld;


public:
    void SetColliderType(COLLIDER2D_TYPE _Type) { m_Type = _Type; }
    void SetAbsolute(bool _bAbsol) { m_bAbsolute = _bAbsol; }
    void SetOffsetPos(Vec2 _vOffset) { m_vOffsetPos = Vec3(_vOffset.x, _vOffset.y, 0.f); }
    void SetOffsetScale(Vec2 _vOffsetScale) { m_vOffsetScale = Vec3(_vOffsetScale.x, _vOffsetScale.y, 1.f); }

    COLLIDER2D_TYPE GetType() { return m_Type; }
    bool IsAbsolute() { return m_bAbsolute; }
    Vec2 GetOffsetPos() { return Vec2(m_vOffsetPos.x, m_vOffsetPos.y); }
    Vec2 GetOffsetScale() { return Vec2(m_vOffsetScale.x, m_vOffsetScale.y); }
    const Matrix& GetColliderWorldMat() { return m_matColWorld; }

public:
    void BeginOverlap(CCollider2D* _OtherCollider);
    void Overlap(CCollider2D* _OtherCollider);
    void EndOverlap(CCollider2D* _OtherCollider);

public:
    virtual void finaltick() override;

public:
    CCollider2D();
    ~CCollider2D();
};