#pragma once
#include <Engine/CScript.h>

enum class MAIN_CAMERA_TYPE
{
    TRACE,
    FIXED,

    NONE,
};

class CMainCameraScript :
    public CScript
{
private:
    MAIN_CAMERA_TYPE m_CamType;

    // CAMEARA_TYPE : TRACE
    CGameObject* m_TraceTarget;
    float        m_Scale; // 카메라 Scale
    Vec3         m_Offset; // 타겟 위치의 추가 offset 값

    // CAMERA_TYPE : FIXED
    Vec3 m_FixedPos;

public:
    void SetTraceTarget(CGameObject* _Target) { m_TraceTarget = _Target; }

public:
    virtual void tick() override;
    virtual void begin() override;

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

    CLONE(CMainCameraScript)
public:
    CMainCameraScript();
    ~CMainCameraScript();
};