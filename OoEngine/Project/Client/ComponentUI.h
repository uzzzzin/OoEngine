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

public:
    virtual void render_tick() = 0;

public:
    ComponentUI(const string& _Title, const string& _ID, COMPONENT_TYPE _Type);
    ~ComponentUI();
};

