#pragma once
#include <Engine/CScript.h>

class CEditorCameraScript :
    public CScript
{
private:
    float   m_CamSpeed;

private:
    void MoveOrthographic();
    void MovePerspective();

public:
    virtual void tick() override;

public:
    CLONE(CEditorCameraScript)

    CEditorCameraScript();
    ~CEditorCameraScript();
};

