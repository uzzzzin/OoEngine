#pragma once
#include "EditorUI.h"

class TreeUI;

// TreeUI에 들어가는 객체 하나 단위의 클래스
class TreeNode
{
private:
    static UINT         g_ID; // 중복 키 값을 막기 위한 고유 ID

    string              m_ID; // 키
    TreeUI*             m_Owner;
    string              m_Title;
    TreeNode*           m_Parent;
    vector<TreeNode*>   m_vecChildNode;

    DWORD_PTR           m_Data; // Node가 담당하는 실체 객체(의 주소)

    bool                m_bFrame; // ImGuiTreeNodeFlags 관련 변수

    bool                m_bClicked; // 클릭됨 변수

public:
    void SetTitle(string _Title) { m_Title = _Title; }
    void SetData(DWORD_PTR _Data) { m_Data = _Data; }
    void SetFrameFlag(bool _Frame) { m_bFrame = _Frame; }

    const string& GetTitle() { return m_Title; }
    DWORD_PTR GetData() { return m_Data; }

    void AddChildNode(TreeNode* _ChildNode)
    {
        m_vecChildNode.push_back(_ChildNode);
        _ChildNode->m_Parent = this;
    }
    const vector<TreeNode*>& GetChildNode() { return m_vecChildNode; }


public:
    void render_tick();

public:
    TreeNode();
    TreeNode(const string& _Title, DWORD_PTR _Data);
    ~TreeNode();

    friend class TreeUI;
};


class TreeUI :
    public EditorUI
{
private:
    TreeNode*   m_RootNode;
    TreeNode*   m_ClickedNode;  // 클릭된 노드

    TreeNode*   m_DragNode;     // 드래그중인 노드
    TreeNode*   m_DropNode;     // 드롭되어진 곳(노드)

    bool        m_bShowRoot;    // RootNode를 화면에 보여줄 지 말지.(visible)
    bool        m_ShowFileName; // 파일의 경로들이 보이지 않도록 할 지. (false : fullpath)

    bool        m_bUseDrag;     // 여기 안에 있는 것을 어디론가 끌고 갈 수 있음.
    bool        m_bUseDrop;     // 어디로부터 끌고 온 것을 여기에 드랍할 수 있음.

    // Left Clicked Selected Node Delegate
    EditorUI* m_SelectedInst;
    UI_DELEGATE_PARAM1  m_SelectedDelegate;

    // Right Clicked Selected Node Delegate
    EditorUI* m_RightSelectedInst;
    UI_DELEGATE_PARAM1  m_RightSelectedDelegate;

    // DragDrop Node Delegate
    EditorUI* m_DragDropInst;
    UI_DELEGATE_PARAM2  m_DragDropDelegate;

public:
    TreeNode* GetClickedNode() { return m_ClickedNode; }

    void SetShowRoot(bool _Show) { m_bShowRoot = _Show; }
    void SetShowFileName(bool _Show) { m_ShowFileName = _Show; }

    void SetUseDrag(bool _Drag) { m_bUseDrag = _Drag; }
    void SetUseDrop(bool _Drop) { m_bUseDrop = _Drop; }

    TreeNode* AddTreeNode(TreeNode* _ParentNode, const string& _NodeTitle, DWORD_PTR _Data = 0);
    void Clear()
    {
        if (nullptr != m_RootNode)
        {
            delete m_RootNode;
            m_RootNode = nullptr;
        }
    }

    void RegisterSelectDelegate(EditorUI* _Inst, UI_DELEGATE_PARAM1 _Func)
    {
        m_SelectedInst = _Inst;
        m_SelectedDelegate = _Func;
    }

    void RegisterRightSelectDelegate(EditorUI* _Inst, UI_DELEGATE_PARAM1 _Func)
    {
        m_RightSelectedInst = _Inst;
        m_RightSelectedDelegate = _Func;
    }

    void RegisterDragDropDelegate(EditorUI* _Inst, UI_DELEGATE_PARAM2 _Func)
    {
        m_DragDropInst = _Inst;
        m_DragDropDelegate = _Func;
    }

private:
    void SetClickedNode(TreeNode* _Node);
    void SetRightClickedNode(TreeNode* _Node);
    void SetDragNode(TreeNode* _Node) { m_DragNode = _Node; }
    void SetDropNode(TreeNode* _Node) { m_DropNode = _Node; }

public:
    virtual void render_tick() override;

public:
    TreeUI(const string& _Title);
    ~TreeUI();

    friend class TreeNode;
};

