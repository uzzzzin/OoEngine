#pragma once
#include "TileMapEditorPanel.h"
class TileMapDetail :
    public TileMapEditorPanel
{
private:
    int startOffset;
    int windowFullSizeX; // Full UI X 길이

public:
    // Atlas Texture를 교체할 때 반응하는 델리게이트 함수
    UINT OnTextureSelected(DWORD_PTR _Selected);

public:
    virtual void render_tick() override;

public:
    TileMapDetail();
    ~TileMapDetail();
};