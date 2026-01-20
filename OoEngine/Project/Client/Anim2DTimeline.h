#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DTimeline :
    public Anim2DEditorPanel
{
private:
    class Anim2DAtlasBrowser* m_AtlasBrowser;

public:
    virtual void render_tick() override;

public:
    Anim2DTimeline();
    ~Anim2DTimeline();
};

