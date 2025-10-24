#pragma once
#include "EditorUI.h"
#include <Engine/CGameObject.h>

enum TME_PANEL
{
    TILEVIEW, // 타일이 찍히는 도화지
    ATLASVIEW, // 타일 팔레트
    TILEMAPDETAIL, // 타일맵 관련 설정값
};

class TileMapEditor :
    public EditorUI
{
private:
    class TileMapEditorPanel* m_Panel[3]; // ENUM : TME_PANEL
    bool  m_PrevActive[3]; // TileMapEditor 창을 끄기 전에, 켜져 있던 창인지 아닌지에 대한 bool값

    // 타겟 GameObject의 TileComponent를 가져와 쓸거임
    // 1. TileMapEditor로 DragDrop하면 Target 세팅
    // 2. TileMap ComponentUI에서 해당 Target 세팅
    CGameObject* m_Target;

public:
    void SetTarget(CGameObject* _Target);
    CGameObject* GetTarget() { return m_Target; }

    TileMapEditorPanel* GetPanel(TME_PANEL _panel) { return m_Panel[_panel]; }

public:
    virtual void render_tick() override;

    virtual void Activate() override;
    virtual void DeActivate() override;
public:
    TileMapEditor();
    ~TileMapEditor();
};

