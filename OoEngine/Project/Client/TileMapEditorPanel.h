#pragma once
#include "EditorUI.h"

#include <Engine/CGameObject.h>

class TileMapEditor;

// TileView, AtlasView, TileMapDetail의 부모 클래스
class TileMapEditorPanel :
    public EditorUI
{
private:
    TileMapEditor* m_Owner; // 본체 TileMapEditor

    // 1. TileMapEditor로 DragDrop하면 Target 세팅
    // 2. TileMap ComponentUI에서 해당 Target 세팅
    CGameObject* m_Target;

public:
    // 각 패널들에서 서로를 잘 가져오기 위함
    class TileView* GetTileView();
    class AtlasView* GetAtlasView();
    class TileMapDetail* GetDetail(); // 이 함수만 TileMapDetail 풀 명칭을 안 쓰고 Detail이라고만 함

    void SetOwner(TileMapEditor* _Owner) { m_Owner = _Owner; }
    void SetTarget(CGameObject* _Target) { m_Target = _Target; }

    TileMapEditor* GetOwner() { return m_Owner; }
    CGameObject* GetTarget() { return m_Target; }

public:
    virtual void render_tick() override;
public:
    TileMapEditorPanel(const string& _Name, const string& _ID);
    ~TileMapEditorPanel();
};