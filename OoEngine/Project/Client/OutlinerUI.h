#pragma once
#include "EditorUI.h"

class TreeUI;
class TreeNode;

class OutlinerUI :
    public EditorUI
{
private:
    TreeUI* m_Tree;

    bool    m_bRightClickedPopup; // GO 우클릭하면 켜지는 팝업 ON/OFF -> true

public:
    void UpdateGO(); // GameObject들을 지속적으로 갱신시켜줄 함수

public:
    virtual void render_tick() override;

private:
    void AddGOToTree(TreeNode* _ParentNode, CGameObject* _GO); // 트리에 GO 넣는 함수

    // 우클릭 팝업 작업
    void RenameGO(); // GO 이름 재설정
    void DeleteGO(); // GO 삭제
    void CreatePrefab(); // GO를 프리팹(파일)으로 만듦

    // Selected Node Delegate Func
    UINT SelectGO(DWORD_PTR _Data);

    // Right Clicked Selected Node Delegate Func
    UINT OnRightClickedFunc(DWORD_PTR _Data);

    // TreeUI에서 DragDrop이 발생하면 호출되는 함수
    UINT DragDropFunc(DWORD_PTR _DragNode, DWORD_PTR _DropNode);

public:
    OutlinerUI();
    ~OutlinerUI();
};

