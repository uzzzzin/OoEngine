#pragma once
#include "EditorUI.h"
class Inspector :
    public EditorUI
{
private:
    CGameObject*    m_SelectedGO;
    EditorUI*       m_TransformUI;

public:
    void SetSelectedGO(CGameObject* _GO);

public:
    virtual void render_tick() override;

public:
    Inspector();
    ~Inspector();
};

