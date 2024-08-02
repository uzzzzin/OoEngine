#pragma once
#include "CComponent.h"

enum class PROJ_TYPE
{
    ORTHOGRAPHIC, // 직교 투영
    PERSPECTIVE,  // 원근 투영
};

class CCamera :
    public CComponent
{
private:

    // 공통
    PROJ_TYPE   m_ProjType;     // 투영 방식
    float   m_AspectRatio;  // 종횡비, 투영 가로세로 비율
    float   m_Near;
    float   m_Far;          // 투영 최대 거리

    // 원근 투영(Perspective)
    float   m_FOV;          // 시야 각

    // 직교 투영(Orthographic)
    float   m_Width;        // 직교투영 가로 길이
    float   m_Scale;        // 직교투영 배율


    // 카메라 소유의 변환에 적용될 행렬
    Matrix  m_matView;
    Matrix  m_matProj;

public:
    PROJ_TYPE GetProjType() { return m_ProjType; }
    float GetFOV() { return m_FOV; }
    float GetScale() { return m_Scale; }
    
    void SetProjType(PROJ_TYPE _Type) { m_ProjType = _Type; }
    void SetFOV(float _FOV) { m_FOV = _FOV; }
    void SetScale(float _Scale) { m_Scale = _Scale; }

public:
    virtual void finaltick() override;

public:
    CCamera();
    ~CCamera();
};

