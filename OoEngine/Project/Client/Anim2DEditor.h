#pragma once
#include "EditorUI.h"
#include <Engine/CAnimator2D.h>

enum ANIM2D_EDITOR_PANEL
{
    ANIM2D_ATLAS_BROWSER, // Atlas Texture 안에 있는 애님을 선택하는 탭
    ANIM2D_TIMELINE, // 선택한 애님들을 순서대로 나열하고, 각 애님 프레임의 디테일을 설정하는 탭
    ANIM2D_PREVIEW, // 만든 애니메이션을 미리 재생해보고 테스트해보는 탭
};
class Anim2DEditor :
    public EditorUI
{
private:
    class Anim2DEditorPanel* m_Panel[3]; // ENUM : ANIM2D_EDITOR_PANEL
    bool  m_PrevActive[3]; // Anim2D Editor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값

    CAnimator2D* m_Target;

public:
    void SetTarget(CAnimator2D* _Target) { m_Target = _Target; }
    CAnimator2D* GetTarget() { return m_Target; }

    Anim2DEditorPanel* GetPanel(ANIM2D_EDITOR_PANEL _panel) { return m_Panel[_panel]; }

public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;

public:
    Anim2DEditor();
    ~Anim2DEditor();
};