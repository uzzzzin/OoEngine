#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DAtlasBrowser :
    public Anim2DEditorPanel
{
private:

public:
    virtual void render_tick() override;
public:
    Anim2DAtlasBrowser();
    ~Anim2DAtlasBrowser();
};

