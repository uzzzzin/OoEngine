#pragma once
#include "CComponent.h"

typedef short MovementDir;

enum MovementDirFlag
{
    MOVE_UP = 0x01,
    MOVE_DOWN = 0x02,
    MOVE_LEFT = 0x04,
    MOVE_RIGHT = 0x08,
};

class CMovement :
    public CComponent
{
private:
    Vec3        m_vForce;            // 누적된 힘
    Vec3        m_vAccel;            // 현재 가속도
    Vec3        m_vVelocity;         // 현재 속도
    Vec3        m_vGravityDir;       // 중력 방향 (정규화)
    float       m_vGravityAccel;     // 중력 가속도
    float       m_fMass;             // 질량
    float       m_fInitSpeed;        // 최소(초기화) 속력 (기본 속도)
    float       m_fMaxSpeed_Ground;  // 지상 최대 속력
    float       m_fMaxSpeed_InAir;   // 공중 최대 속력
    float       m_fFrictionScale;    // 마찰 크기 (속도감소율)
    bool        m_bUseGravity;       // 중력 적용 여부
    bool        m_bGround;           // 이번 프레임의 최종 땅 판정 / 땅 위 (지면 접촉 여부)
    bool        m_bGroundCheck;     // [임시] 이번 프레임에 충돌체가 닿았는지 체크하는 용도
    MovementDir m_MoveDir;           // Move 방향

public:
    void SetForce(Vec3 _vForce) { m_vForce = _vForce; }
    void AddForce(Vec3 _vForce) { m_vForce += _vForce; }
    void SetVelocity(Vec3 _vVelocity) { m_vVelocity = _vVelocity; }
    void SetGravityDir(Vec3 _vGravityDir) { m_vGravityDir = _vGravityDir; }
    void SetGravityAccel(float _vGravityAccel) { m_vGravityAccel = _vGravityAccel; }
    void SetMass(float _Mass) { m_fMass = _Mass; }
    void SetInitSpeed(float _Speed) { m_fInitSpeed = _Speed; }
    void SetMaxSpeed_Ground(float _Speed) { m_fMaxSpeed_Ground = _Speed; }
    void SetMaxSpeed_InAir(float _Speed) { m_fMaxSpeed_InAir = _Speed; }
    void SetFrictionScale(float _F) { m_fFrictionScale = _F; }
    void SetGround(bool _Ground) { if (_Ground) { m_vVelocity.y = 0.f; } m_bGround = _Ground; }
    void SetUseGravity(bool _Use) { m_bUseGravity = _Use; }
    Vec3 MakeMoveToForce() { return m_vAccel * m_fMass; }
    void SetGroundCheck(bool _b) { m_bGroundCheck = _b; }

    Vec3 GetForce() { return m_vForce; }
    Vec3 GetVelocity() { return m_vVelocity; }
    Vec3 GetAccel() { return m_vAccel; }
    Vec3 GetGravityDir() { return m_vGravityDir; }
    float GetGravityAccel() { return m_vGravityAccel; }
    float GetMass() { return m_fMass; }
    float GetInitSpeed() { return m_fInitSpeed; }
    float GetMaxSpeed_Ground() { return m_fMaxSpeed_Ground; }
    float GetMaxSpeed_InAir() { return m_fMaxSpeed_InAir; }
    float GetFrictionScale() { return m_fFrictionScale; }
    bool IsUseGravity() { return m_bUseGravity; }
    bool IsGround() { return m_bGround; }

public:
    MovementDir GetMoveDir() { return m_MoveDir; }
    void UpdateMoveDir(); // 이동 방향을 갱신하는 함수
public:
    virtual void begin() override;
    virtual void finaltick() override;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

    CLONE(CMovement)
public:
    CMovement();
    CMovement(const CMovement& _Origin);
    ~CMovement();
};