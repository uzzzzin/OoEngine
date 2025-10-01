#pragma once
#include "ComponentUI.h"
class MeshRenderUI :
    public ComponentUI
{
private:
    int startOffset;
    int nextItemWidth;

    int WindowFullSizeX; // Full UI X 길이

public:
    // 더블클릭되어 선택된 머터리얼로 GO를 세팅하는 델리게이트 함수
    UINT OnMaterialSelected(DWORD_PTR _Selected);
    UINT OnMeshSelected(DWORD_PTR _Selected);

public:
    void render_tick() override;
public:
    MeshRenderUI();
    ~MeshRenderUI();
};

