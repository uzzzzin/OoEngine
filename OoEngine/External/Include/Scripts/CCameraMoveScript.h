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

public:
    CLONE(CCameraMoveScript)
    CCameraMoveScript();
    ~CCameraMoveScript();
};

