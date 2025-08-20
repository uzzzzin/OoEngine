#pragma once
#include "EditorUI.h"
class ListUI :
    public EditorUI
{
private:
    int                 m_ClickedIdx;
    vector<string>      m_vecList;

    EditorUI*           m_Inst;
    UI_DELEGATE_PARAM1  m_Delegate;

public:
    const string& GetClicked() { return m_vecList[m_ClickedIdx]; }

    void AddItem(const string& _Item) { m_vecList.push_back(_Item); }
    void AddItem(vector<string>& _vec) { m_vecList.insert(m_vecList.end(), _vec.begin(), _vec.end()); }

    void RegisterDBClickDelegate(EditorUI* _Inst, UI_DELEGATE_PARAM1 _Func)
    {
        m_Inst = _Inst;
        m_Delegate = _Func;
    }

public:
    virtual void DeActivate() override;
    virtual void render_tick() override;
public:
    ListUI();
    ~ListUI();
};