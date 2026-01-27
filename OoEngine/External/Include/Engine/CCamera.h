#pragma once
#include "CComponent.h"

enum class PROJ_TYPE
{
    PERSPECTIVE,  // 원근 투영
    ORTHOGRAPHIC, // 직교 투영
};

class CCamera :
    public CComponent
{
private:

    // Camera 우선순위
    int m_CameraPriority; // RenderMgr를 통해 Render하는 Camera의 우선순위 ( Main Camera(0) )

    // 공통
    PROJ_TYPE   m_ProjType;     // 투영 방식
    float       m_AspectRatio;  // 종횡비, 투영 가로세로 비율
    float       m_Near;
    float       m_Far;          // 투영 최대 거리

    // 원근 투영(Perspective)
    float   m_FOV;          // 시야 각

    // 직교 투영(Orthographic)
    // 카메라가 직교 투영할 때 유효한 범위
    float   m_Width;        // 직교투영 가로 길이
    float   m_Scale;        // 직교투영할 범위의 배율. 커질 수록 찍는 범위가 늘어남


    // 카메라 소유의 변환에 적용될 행렬
    Matrix  m_matView;
    Matrix  m_matProj;

    // 레이어 소속의 GO가 렌더링 되는지 안 되는지에 대한 변수
    // 카메라마다 어떤 레이어를 렌더링할지 선택적으로 결정할 수 있도록 하기 위함.
    // 비트 연산을 통해 32개의 레이어 모두 한 변수로 관리 가능.
    UINT    m_bLayerRenderActive;

    // 물체 분류 (Shader Domain)
    vector<CGameObject*>    m_vecOpaqueGO;
    vector<CGameObject*>    m_vecMaskedGO;
    vector<CGameObject*>    m_vecTransparentGO;
    vector<CGameObject*>    m_vecPostProcessGO;

public:
    const Matrix& GetViewMat() { return m_matView; }
    const Matrix& GetProjMat() { return m_matProj; }

    PROJ_TYPE GetProjType() { return m_ProjType; }
    float GetFOV() { return m_FOV; }
    float GetScale() { return m_Scale; }
    float GetWidth() { return m_Width; }
    float GetAspectRatio() { return m_AspectRatio; }
    float GetFar() { return m_Far; }
    float GetNear() { return m_Near; }

    int GetCameraPriority() { return m_CameraPriority; }
    UINT GetLayerRenderActive() { return m_bLayerRenderActive; }
    
    void SetProjType(PROJ_TYPE _Type) { m_ProjType = _Type; }
    void SetFOV(float _FOV) { m_FOV = _FOV; }
    void SetScale(float _Scale) { m_Scale = _Scale; }
    void SetWidth(float _Width) { m_Width = _Width; }
    void SetFar(float _Far) { m_Far = _Far; }
    void SetNear(float _Near) { m_Near = _Near; }

    void SetCameraPriority(int _Priority);

    // Layer Render Active
    void LayerRenderActive(UINT _LayerNum, bool _bCheck);
    void LayerRenderActive(const wstring& _strLayerName, bool _bCheck);
    void LayerRenderActiveToggle(UINT _LayerNum);
    void LayerRenderAllActive() { m_bLayerRenderActive = 0xffffffff; }
    void LayerRenderAllDeactive() { m_bLayerRenderActive = 0x00000000; }

public:
    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

    virtual void begin() override;
    virtual void finaltick() override;
    void SortGOByShaderDomain(); // 쉐이더 도메인에 따라 GO를 분류
    void render();

private:
    void render_opaque();
    void render_masked();
    void render_transparent();
    void render_postprocess();

private:
    //void render(vector<CGameObject*>& _vecGO);

public:
    CLONE(CCamera)
    CCamera();
    CCamera(const CCamera& _Other);
    ~CCamera();
};

