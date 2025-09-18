#pragma once
#include <Engine/CScript.h>
class CCameraMoveScript :
    public CScript
{
private:
    float       m_CamSpeed;
public:
    virtual void tick();

private:
    void MoveOrthographic();
    void MovePerspective();

    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

    CLONE(CCameraMoveScript)
public:
    CCameraMoveScript();
    ~CCameraMoveScript();
};

