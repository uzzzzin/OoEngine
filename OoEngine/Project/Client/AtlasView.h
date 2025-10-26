#pragma once
#include "TileMapEditorPanel.h"
class AtlasView :
    public TileMapEditorPanel
{
private:
    float m_ZoomScale; // 아틀라스 줌 스케일
public:
    virtual void render_tick() override;

public:
    AtlasView();
    ~AtlasView();
};

