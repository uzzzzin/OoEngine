#pragma once
#include "EditorUI.h"

class TreeUI;

// TreeUI에 들어가는 객체 하나 단위의 클래스
class TreeNode
{
private:
    TreeUI*             m_Owner;
    string              m_Title;
    TreeNode*           m_Parent;
    vector<TreeNode*>   m_vecChildNode;

    DWORD_PTR           m_Data; // Node가 담당하는 실체 객체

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
    TreeNode*   m_ClickedNode; // 클릭된 노드

    bool        m_bShowRoot; // RootNode를 화면에 보여줄 지 말지.(visible)
    bool        m_ShowFileName; // 파일의 경로들이 보이지 않도록 할 지. (false : fullpath)

    // Delegate
    EditorUI* m_SelectedInst;
    UI_DELEGATE_PARAM1  m_SelectedDelegate;

public:
    void SetShowRoot(bool _Show) { m_bShowRoot = _Show; }
    void SetShowFileName(bool _Show) { m_ShowFileName = _Show; }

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

private:
    void SetClickedNode(TreeNode* _Node);
public:
    virtual void render_tick() override;

public:
    TreeUI(const string& _Title);
    ~TreeUI();

    friend class TreeNode;
};

