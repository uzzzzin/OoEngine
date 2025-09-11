#pragma once
#include "ComponentUI.h"

class CScript;

class ScriptUI :
    public ComponentUI
{
private:
    CScript*    m_TargetScript;

    int         m_MaxDescWidth;
    int         m_MaxDescWidthOffset;
    int         m_MaxItemWidth;

    // 현재 클릭된 텍스쳐 Property
    int   ClickedTexPropertyIndex;

private:
    UINT OnTextureSelected(DWORD_PTR _Selected);

public:
    void SetScript(CScript* _Script);

public:
    void render_tick() override;

public:
    ScriptUI();
    ~ScriptUI();
};