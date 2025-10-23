#pragma once
#include "EditorUI.h"

enum TME_PANEL
{
    TILEVIEW,
    ATLASVIEW,
    TILEMAPDETAIL,
};

class TileMapEditor :
    public EditorUI
{
private:
    class TileMapEditorPanel* m_Panel[3];
    bool  m_PrevActive[3]; // TileMapEditor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값

public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;
public:
    TileMapEditor();
    ~TileMapEditor();
};

