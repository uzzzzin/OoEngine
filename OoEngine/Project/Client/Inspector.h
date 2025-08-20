#pragma once
#include "EditorUI.h"

class CGameObject;
class ComponentUI;

class Inspector :
    public EditorUI
{
private:
    CGameObject*    m_TargetGO;
    ComponentUI*    m_arrComUI[(UINT)COMPONENT_TYPE::END];

public:
    // ComponentUI에게 TargetGO를 세팅해줌.
    void SetTargetGO(CGameObject* _GO);
    CGameObject* GetTargetGO() { return m_TargetGO; }

public:
    virtual void render_tick() override;

private:
    void CreateComponentUI();

public:
    Inspector();
    ~Inspector();
};

