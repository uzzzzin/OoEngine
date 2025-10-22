#pragma once
#include "EditorUI.h"
class TileMapEditor :
    public EditorUI
{
private:
    class TileView*         m_TileView;
    class AtlasView*        m_AtlasView;
    class TileMapDetail*    m_TileMapDetail;

    // TileMapEditor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값
    bool m_PrevActiveTileView;
    bool m_PrevActiveAtlasView;
    bool m_PrevActiveTileMapDetail;

public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;
public:
    TileMapEditor();
    ~TileMapEditor();
};

