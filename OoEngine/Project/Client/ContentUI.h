#pragma once
#include "EditorUI.h"

class TreeUI;

class ContentUI :
    public EditorUI
{
private:
    TreeUI* m_Tree;

public:
    void UpdateContent(); // 컨텐츠들을 지속적으로 갱신시켜줄 함수

private:
    UINT SelectAsset(DWORD_PTR _Data); // 델리게이트 등록된 함수

public:
    virtual void render_tick() override;

public:
    ContentUI();
    ~ContentUI();
};

