#pragma once
#include "EditorUI.h"
class MenuUI :
    public EditorUI
{
private:

public:
    void Item_File();
    void Item_Level();
    void Item_LevelState();
    void Item_GameObject();
    void Item_Asset();
    void Item_Editor();
    void Item_Layer();
public:
    void tick() override; // tick() 자체를 MenuUI는 따로 사용
    void render_tick() override;

public:
    MenuUI();
    ~MenuUI();
};

