#pragma once
#include "TileMapEditorPanel.h"
class TileView :
    public TileMapEditorPanel
{
private:
    float m_DefaultScale; // 아틀라스 기본 스케일 (텍스쳐 기본 가로값)
    float m_ZoomScale; // 아틀라스 줌 스케일

    Vec2 m_AtlasTopLeft; // 아틀라스 좌상단 좌표
    Vec2 m_AtlasDownRight; // 아틀라스 우하단 좌표

    float m_CapturedTexRenderWidth; // 타일맵 객체가 캡쳐된 텍스쳐가 TileView에서 렌더되는 크기 width
    float m_CapturedTexRenderHeight; // 타일맵 객체가 캡쳐된 텍스쳐가 TileView에서 렌더되는 크기 Height
public:
    virtual void render_tick() override;
    virtual void DeActivate() override;

    TileView();
    ~TileView();
};

