#pragma once
#include "CComponent.h"
class CTransform :
    public CComponent
{
private:
    // Relative --> 부모가 있다면 부모의 상대적인 정보
    Vec3    m_vRelativePos;
    Vec3    m_vRelativeScale;   // 크기의 배율
    Vec3    m_vRelativeRotation;
    Vec3    m_arrRelativeDir[3]; // = Relative Dir, 오브젝트가 향하는 방향 [ Right, Up, Front ] 

    Vec3    m_arrWorldDir[3];

    Matrix  m_matWorld;
    bool    m_bAbsolute; // 절대적인 scale 인지 (this GO가 부모 GO의 스케일(scale) 영향을 받으면 false)

    Vec3    m_vPrevWorldPos;
    Vec3    m_vCurWorldPos;

public:
    virtual void UpdateData() override;
    virtual void finaltick() override;

public:
    Vec3 GetRelativePos() { return m_vRelativePos; }
    Vec3 GetRelativeScale() { return m_vRelativeScale; }
    Vec3 GetRelativeRotation() { return m_vRelativeRotation; }
    const Matrix& GetWorldMat() { return m_matWorld; }
    Vec3 GetRelativeDir(DIR_TYPE _type) { return m_arrRelativeDir[(UINT)_type]; }
    Vec3 GetWorldDir(DIR_TYPE _type) { return m_arrWorldDir[(UINT)_type]; }
    Vec3 GetWorldPos() { return m_matWorld.Translation(); } // _41,_42,_43
    Vec3 GetWorldScale();
    Vec3 GetWorldRot();
    bool IsAbsolute() { return m_bAbsolute; }
    Vec3 GetPrevWorldPos() { return m_vPrevWorldPos; }
    Vec3 GetCurWorldPos() { return m_vCurWorldPos; }

    void SetRelativePos(Vec3 _Pos) { m_vRelativePos = _Pos; }
    void SetRelativeScale(Vec3 _Scale) { m_vRelativeScale = _Scale; }
    void SetRelativeRotation(Vec3 _Rotation) { m_vRelativeRotation = _Rotation; }
    void SetWorldMat(const Matrix _matWorld) { m_matWorld = _matWorld; }
    void SetAbsolute(bool _bAbsolute) { m_bAbsolute = _bAbsolute; }

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

public:
    CLONE(CTransform) // 딱히 복사 생성 구현 필요 없음
    CTransform();
    ~CTransform();
};

