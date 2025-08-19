#pragma once
#include "EditorUI.h"

#include <Engine/CGameObject.h>

class ComponentUI :
    public EditorUI
{
private:
    CGameObject*            m_TargetGO;
    const COMPONENT_TYPE    m_Type;

public:
    void SetTarget(CGameObject* _TargetGO);
    CGameObject* GetTarget() { return m_TargetGO; }
    COMPONENT_TYPE GetComponentType() { return m_Type; }

protected:
    //// 각 Component이름의 타이틀을 보여주는 함수.
    //// 자식 Component는 무조건 타이틀 출력하고 시작.
    //void DrawComponentTitle();

public:
    virtual void render_tick() = 0;

public:
    ComponentUI(const string& _Title, const string& _ID, COMPONENT_TYPE _Type);
    ~ComponentUI();
};

