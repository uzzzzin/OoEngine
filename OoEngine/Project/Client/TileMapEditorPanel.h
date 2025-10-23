#pragma once
#include "EditorUI.h"

// TileView, AtlasView, TileMapDetail의 부모 클래스
class TileMapEditorPanel :
    public EditorUI
{
private:
    class TileMapEditor* m_Owner;

public:

public:
    TileMapEditorPanel(const string& _Name, const string& _ID);
    ~TileMapEditorPanel();
};