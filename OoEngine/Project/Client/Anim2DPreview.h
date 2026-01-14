#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DPreview :
    public Anim2DEditorPanel
{
private:

public:
    virtual void render_tick() override;

public:
    Anim2DPreview();
    ~Anim2DPreview();
};

