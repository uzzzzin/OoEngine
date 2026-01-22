#pragma once
#include "Anim2DEditorPanel.h"
class Anim2DPreview :
    public Anim2DEditorPanel
{
private:
    int m_curPlayFrameCount; // 현재 플레이중인 프레임 넘버

    bool m_bSizeMode; // true : 게임에서 실제 렌더링되는 크기, false : Preview에 최적화된 크기
    bool m_bRepeat; // true : Anim Repeat
public:
    void Play();
    void Pause();
    void Stop();

    void PrevFrame();
    void NextFrame();

    void RepeatCheck();
    void RenderSizeOption();

    void AnimCreate();
public:
    virtual void render_tick() override;

public:
    Anim2DPreview();
    ~Anim2DPreview();
};

