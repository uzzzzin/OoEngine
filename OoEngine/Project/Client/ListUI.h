#pragma once
#include "EditorUI.h"
class ListUI :
    public EditorUI
{
private:
    int             m_ClickedIdx;
    vector<string>  m_vecList;

public:
    void AddItem(const string& _Item)
    {
        m_vecList.push_back(_Item);
    }

public:
    virtual void render_tick() override;
public:
    ListUI();
    ~ListUI();
};

