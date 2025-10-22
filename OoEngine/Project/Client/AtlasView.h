#pragma once
#include "EditorUI.h"
class AtlasView :
    public EditorUI
{
private:

public:
    virtual void render_tick() override;

public:
    AtlasView();
    ~AtlasView();
};

