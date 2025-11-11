#pragma once
#include "TileMapEditorPanel.h"
class AtlasView :
    public TileMapEditorPanel
{
private:
    float m_DefaultScale; // 아틀라스 기본 스케일 (텍스쳐 기본 가로값)
    float m_ZoomScale; // 아틀라스 줌 스케일

    Vec2 m_AtlasTopLeft; // 아틀라스 좌상단 좌표
    Vec2 m_AtlasDownRight; // 아틀라스 우하단 좌표

    int  m_ClickedTileIdx; // 아틀라스 텍스쳐에서 클릭한 타일의 텍스쳐

    float m_AtlasRenderWidth; // 아틀라스 텍스쳐가 AtlasView에서 렌더되는 크기 width
    float m_AtlasRenderHeight; // 아틀라스 텍스쳐가 AtlasView에서 렌더되는 크기 Height

public:
    void GetClickedTileIndex(); // 아틀라스 텍스쳐 클릭했을 때의 타일 인덱스 계산하는 함수

    void DrawClickedTileRect(); // 클릭한 타일을 강조하고자 Rect 색칠하는 함수

    int GetCurClickedIdx() { return m_ClickedTileIdx; }

public:
    virtual void render_tick() override;

public:
    AtlasView();
    ~AtlasView();
};

