#pragma once
#include "EditorUI.h"

#include <Engine/CAnimator2D.h>

class Anim2DEditor;

// Atlas Browser, Anim2D Timeline, Anim2D Preview의 부모 클래스
class Anim2DEditorPanel :
    public EditorUI
{
private:
    Anim2DEditor* m_OwnerEditor; // 본체 Anim2D Editor

    // Animator2D Component UI에서 해당 Target 세팅
    CGameObject* m_Target;

public:
    void SetOwnerEditor(Anim2DEditor* _Owner) { m_OwnerEditor = _Owner; }
    void SetTarget(CGameObject* _Target) { m_Target = _Target; }

    Anim2DEditor* GetOwnerEditor() { return m_OwnerEditor; }
    CGameObject* GetTarget() { return m_Target; }

public:
    virtual void LoadAnimFrmData() = 0;
public:
    virtual void render_tick() = 0;

public:
    Anim2DEditorPanel(const string& _Name, const string& _ID);
    ~Anim2DEditorPanel();
};

