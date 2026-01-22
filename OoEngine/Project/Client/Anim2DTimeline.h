#pragma once
#include "Anim2DEditorPanel.h"

struct tAnimFrm;

// ImGui::Image로 렌더하기 위해 필요한 값들이 담겨있음.
// 이대로 Preview로 넘김
struct tTimelineRender
{
    ImVec2 FrameRenderSize; // 렌더할 Width, Height
    ImVec2 pUVLeftTop;      // LeftTop(UV)
    ImVec2 pUVDownRight;    // DownRight(UV)
};

class Anim2DTimeline :
    public Anim2DEditorPanel
{
private:
    class Anim2DAtlasBrowser* m_AtlasBrowser;
    vector<tAnimFrm> m_vecAnimFrms;

    // 현재 편집중인 애님의 아틀라스 텍스쳐에서의 SliceSize
    // SliceSize는 AtlasBrowser의 그리드 개수로 결정됨
    Vec2 m_curAnimAtlasSliceSize;

    // Preview로 보내기 위한 Frame 렌더 정보들
    vector<tTimelineRender> m_vecFrmRender;

public:
    // 아틀라스 텍스쳐의 프레임 부분을 자르고 계산하여 렌더링하는 함수
    // 인자는 AtlasBrowser의 m_vecClickedCellIdx의 인덱스 == m_vecAnimFrms의 인덱스
    // m_vecFrmRender을 채우는 곳이기도 해요
    void RenderAtlasFrame(int _FrmIdx);

    void SetSliceSize(Vec2 _SliceSize) { m_curAnimAtlasSliceSize = _SliceSize; }
    
    const vector<tAnimFrm>& GetVecAnimFrms() { return m_vecAnimFrms; }

    //! !!!!!!!!!!!! Preview는 이 정보 토대로 재생만 해주면 됨
    const vector<tTimelineRender>& GetVecFrmRender() { return m_vecFrmRender; }

    // AtlasBrowser에서 Grid 세팅 초기화 시 Timeline에서도 해야할 것들
    void ResetTimeline();

public:
    virtual void render_tick() override;

public:
    Anim2DTimeline();
    ~Anim2DTimeline();
};

