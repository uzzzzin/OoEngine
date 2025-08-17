#pragma once
#include "EditorUI.h"
class TransformUI :
    public EditorUI
{
private:

public:
    void render_tick() override;

public:
    TransformUI();
    ~TransformUI();
};

