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

    // Selected Node Delegate Func
    UINT SelectGO(DWORD_PTR _Data);

    // TreeUI에서 DragDrop이 발생하면 호출되는 함수
    UINT DragDropFunc(DWORD_PTR _DragNode, DWORD_PTR _DropNode);

public:
    OutlinerUI();
    ~OutlinerUI();
};

