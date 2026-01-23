#pragma once
#include "EditorUI.h"
#include <Engine/CAnim.h>

enum ANIM2D_EDITOR_PANEL
{
    ANIM2D_ATLAS_BROWSER, // Atlas Texture 안에 있는 애님을 선택하는 탭
    ANIM2D_TIMELINE, // 선택한 애님들을 순서대로 나열하고, 각 애님 프레임의 디테일을 설정하는 탭
    ANIM2D_PREVIEW, // 만든 애니메이션을 미리 재생해보고 테스트해보는 탭
};

enum ANIM2D_EDITOR_MODE
{
    ANIM2D_EDIT, // 기존 Anim 편집 상태
    ANIM2D_NEW, // 새 애님 생성 상태
};

class Anim2DEditor :
    public EditorUI
{
private:
    ANIM2D_EDITOR_MODE m_EditorMode; // 에디터 상태

    class Anim2DEditorPanel* m_Panel[3]; // ENUM : ANIM2D_EDITOR_PANEL
    bool  m_PrevActive[3]; // Anim2D Editor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값

    CGameObject* m_Target;

public:
    void SetTarget(CGameObject* _Target);
    CGameObject* GetTarget() { return m_Target; }

    Anim2DEditorPanel* GetPanel(ANIM2D_EDITOR_PANEL _panel) { return m_Panel[_panel]; }

    void SetMode(ANIM2D_EDITOR_MODE _mode) { m_EditorMode = _mode; }
    ANIM2D_EDITOR_MODE GetMode() { return m_EditorMode; }

public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;

public:
    Anim2DEditor();
    ~Anim2DEditor();
};