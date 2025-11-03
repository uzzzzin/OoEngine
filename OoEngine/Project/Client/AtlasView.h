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

public:
    void GetClickedTileIndex(); // 아틀라스 텍스쳐 클릭했을 때의 타일 인덱스 계산하는 함수

public:
    virtual void render_tick() override;

public:
    AtlasView();
    ~AtlasView();
};

