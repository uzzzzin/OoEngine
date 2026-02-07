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

    bool            m_bAbsolute;        // Owner의 Scale에 영향을 받을지 말지, true : Owner의 크기에 영향을 받지 않음(절대 고정 크기). 받으면 false
    Vec3            m_vOffsetScale;     //absolute : true면 절대적인 가로세로 크기값, false면 Owner로 부터 상대적인 크기 배율
    Vec3            m_vOffsetRotate;    // Owner로 부터 상대적인 회전 (자전)
    Vec3            m_vOffsetPos;       // absolute : true면 절대 크기만큼 오프셋, false면 Owner 크기의 배율만큼 오프셋
    Matrix          m_matColWorld;      // 콜라이더의 정보를 담은 행렬

    bool            m_bActive;          // 충돌체 활성화/비활성화 여부
    bool            m_bWillDeactive;      // 충돌체가 다음 프레임에 비활성화 될 거예요 
    // true : 비활성화/ false : 비활성화 안 되지롱 
    // (충돌체 Deactive 지연 처리를 위함)

    Vec3            m_vFinalPos;        // Collider의 최종 포지션
    Vec3            m_vPrevFinalPos;    // 이전 틱의 Collider의 최종 포지션
    LAST_COL_DIR    m_lastColDir;       // 마지막으로 충돌한 것은 어느 방향으로부터 충돌되었는지

public:
    void SetColliderType(COLLIDER2D_TYPE _Type) { m_Type = _Type; }
    void SetAbsolute(bool _bAbsol) { m_bAbsolute = _bAbsol; }
    void SetOffsetPos(Vec2 _vOffset) { m_vOffsetPos = Vec3(_vOffset.x, _vOffset.y, 0.f); }
    void SetOffsetScale(Vec2 _vOffsetScale) { m_vOffsetScale = Vec3(_vOffsetScale.x, _vOffsetScale.y, 1.f); }
    void SetOffsetRotationZ(float _fAngle) { m_vOffsetRotate.z = _fAngle; } // 2D는 Z값만 회전

    COLLIDER2D_TYPE GetType() { return m_Type; }
    bool IsAbsolute() { return m_bAbsolute; }
    Vec2 GetOffsetPos() { return Vec2(m_vOffsetPos.x, m_vOffsetPos.y); }
    Vec2 GetOffsetScale() { return Vec2(m_vOffsetScale.x, m_vOffsetScale.y); }
    float GetOffsetRotationZ() { return m_vOffsetRotate.z; }
    const Matrix& GetColliderWorldMat() { return m_matColWorld; }
    bool IsActive() { return m_bActive; }
    bool IsWillDeactive() { return m_bWillDeactive; }

    // GO 위치가 아니라 콜라이더(충돌박스)의 월드 위치 (center 기준)
    Vec3 GetColliderFinalPos(); // Offset Position을 반영한 진짜 Collider2D 위치
    // GO 크기가 아니라 콜라이더(충돌박스)의 월드 크기 (center 기준)
    Vec3 GetColliderFinalScale(); // Abolute 계산을 끝낸 진짜 Collider2D 크기

    Vec3 GetColliderPrevFinalPos() { return m_vPrevFinalPos; }
    LAST_COL_DIR GetLastColDir() { return m_lastColDir; }
    void SetLastColDir(LAST_COL_DIR _dir) { m_lastColDir = _dir; }


    void ActivateCollision();   // 충돌체를 활성화하겠어요.
    void DeactivateCollision(); // 충돌체를 비활성화하겠어요.

public:
    void BeginOverlap(CCollider2D* _OtherCollider);
    void Overlap(CCollider2D* _OtherCollider);
    void EndOverlap(CCollider2D* _OtherCollider);

public:
    virtual void finaltick() override;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;
public:
    CLONE(CCollider2D)
    CCollider2D();
    CCollider2D(const CCollider2D& _Other);
    ~CCollider2D();

    friend class CTaskMgr; // Collider2D Deactive 지연 처리를 위함
};