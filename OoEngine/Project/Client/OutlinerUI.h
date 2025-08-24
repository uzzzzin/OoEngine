#pragma once
#include "EditorUI.h"

class TreeUI;
class TreeNode;

class OutlinerUI :
    public EditorUI
{
private:
    TreeUI* m_Tree;

public:
    void UpdateGO(); // GameObject들을 지속적으로 갱신시켜줄 함수

public:
    virtual void render_tick() override;

private:
    void AddGOToTree(TreeNode* _ParentNode, CGameObject* _GO); // 트리에 GO 넣는 함수
    UINT SelectGO(DWORD_PTR _Data); // 델리게이트 등록된 함수

public:
    OutlinerUI();
    ~OutlinerUI();
};

