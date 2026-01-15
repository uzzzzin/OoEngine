#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DAtlasBrowser :
    public Anim2DEditorPanel
{
private:
    Ptr<CTexture> m_SelectedAtlasTex; // 선택된 아틀라스 텍스쳐

    float m_DefaultScale; // 아틀라스 기본 스케일 (텍스쳐 기본 가로값)
    float m_ZoomScale; // 아틀라스 줌 스케일

    Vec2 m_AtlasTopLeft; // 아틀라스 좌상단 좌표
    Vec2 m_AtlasDownRight; // 아틀라스 우하단 좌표

    float m_AtlasRenderWidth; // 아틀라스 텍스쳐가 Panel에서 렌더되는 크기 width
    float m_AtlasRenderHeight; // 아틀라스 텍스쳐가 Panel에서 렌더되는 크기 Height

public:
    void GetAtlasTexFromFileDialog(); // 파일탐색기 열어서 텍스쳐 단일 선택

public:
    virtual void render_tick() override;

public:
    Anim2DAtlasBrowser();
    ~Anim2DAtlasBrowser();
};

