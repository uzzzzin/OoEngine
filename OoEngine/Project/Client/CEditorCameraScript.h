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

    //TODO 추후 구현할 부분이 있는 지 확인
    virtual void SaveToFile(FILE* _File) {};
    virtual void LoadFromFile(FILE* _File) {};

    CLONE(CEditorCameraScript)
public:
    CEditorCameraScript();
    ~CEditorCameraScript();
};

