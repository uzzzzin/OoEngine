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

// ImGui::Image로 렌더하기 위해 필요한 값들이 담겨있음.
// 이대로 Preview로 넘김
struct tTimelineRender
{
    ImVec2 FrameRenderSize; // 렌더할 Width, Height
    ImVec2 pUVLeftTop;      // LeftTop(UV)
    ImVec2 pUVDownRight;    // DownRight(UV)
};

class Anim2DEditor :
    public EditorUI
{
private:
    ANIM2D_EDITOR_MODE m_EditorMode; // 에디터 상태

    class Anim2DEditorPanel* m_Panel[3]; // ENUM : ANIM2D_EDITOR_PANEL
    bool  m_PrevActive[3]; // Anim2D Editor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값

    CGameObject* m_Target;

    // Atlas Browser
    Ptr<CTexture> m_SelectedAtlasTex; // 선택된 아틀라스 텍스쳐
    vector<int> m_vecClickedCellIdx; // 클릭한 조각들의 인덱스 모음 --> 순서대로 애님이 될 거시예요

    // Timeline
    vector<tAnimFrm> m_vecAnimFrms; // 애님 프레임 데이터들이 담긴 벡터
    vector<tTimelineRender> m_vecFrmRender;  // Preview로 보내기 위한 Frame 렌더 정보들

    // Preview
    char m_AnimKey[256]; // EDIT : 편집할 Anim의 key, NEW : 새로 만들 Anim의 Key

public:
    void SetSelectedAtlasTex(Ptr<CTexture> _tex) { m_SelectedAtlasTex = _tex; };
    Ptr<CTexture> GetSelectedAtlasTex() { return m_SelectedAtlasTex; }

    void AddVecClickedCellIdx(int _idx) { m_vecClickedCellIdx.push_back(_idx); }
    void ResetVecClickedCellIdx() { m_vecClickedCellIdx.clear(); }
    vector<int> GetVecClickedIdx() { return m_vecClickedCellIdx; }

    
    void AddVecAnimFrms(tAnimFrm _frms) { m_vecAnimFrms.push_back(_frms); }
    vector<tAnimFrm>& GetVecAnimFrms() { return m_vecAnimFrms; }
    void ResetVecAnimFrms() { return m_vecAnimFrms.clear(); }

    void AddVecFrmRender(tTimelineRender _render) { m_vecFrmRender.push_back(_render); }
    vector<tTimelineRender>& GetVecFrmRender() { return m_vecFrmRender; }
    void ResetVecFrmRender() { m_vecFrmRender.clear(); }
    
    const char* GetAnimKey() const { return m_AnimKey;}
    void SetAnimKey(const char* key)
    {
        if (!key)
        {
            m_AnimKey[0] = '\0';
            return;
        }
        strncpy_s(m_AnimKey, key, sizeof(m_AnimKey) - 1);
    }

public:
    void SetTarget(CGameObject* _Target);
    CGameObject* GetTarget() { return m_Target; }

    Anim2DEditorPanel* GetPanel(ANIM2D_EDITOR_PANEL _panel) { return m_Panel[_panel]; }

    void SetMode(ANIM2D_EDITOR_MODE _mode) { m_EditorMode = _mode; }
    ANIM2D_EDITOR_MODE GetMode() { return m_EditorMode; }

public:
    void LoadAnimFrmData(); // Anim Key를 기준으로 Anim2D Editor에서 필요한 Anim 데이터를 로드합니다
public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;

public:
    Anim2DEditor();
    ~Anim2DEditor();
};