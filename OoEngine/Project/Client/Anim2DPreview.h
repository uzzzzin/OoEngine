#pragma once
#include "Anim2DEditorPanel.h"

enum PreviewState
{
    PLAY,
    PAUSE,
    STOP,
};

class Anim2DPreview :
    public Anim2DEditorPanel
{
private:
    int m_curPlayFrameCount; // 현재 플레이중인 프레임 넘버

    bool m_bFinish; // 현재 Anim이 끝났는지. true 면 끝난거임
    float m_accTime; // 애니메이션 Play 누적 시간

    bool m_bSizeMode; // true : 게임에서 실제 렌더링되는 크기, false : Preview에서 자유롭게 확대 축소 가능
    bool m_bRepeat; // 이건 에디터용 Repeat 변수, true : Anim Repeat

    bool m_State[3]; // PLAY, PAUSE, STOP 상태 관리

    float m_ZoomScale; // Anim Frame 줌 스케일

    char m_NewAnimKey[256]; // 새로 만들 Anim의 Key

    bool m_bNoAnimKeyMsg; // AnimKey 없이 Anim을 만드려 했다면, 메시지를 띄우기 위한 ONOFF 변수, true일 때만 메시지 보임

public:
    void Play();
    void Pause();
    void Stop();

    void PrevFrame();
    void NextFrame();

    void AnimCreate();

public:
    virtual void LoadAnimFrmData() override;

public:
    virtual void render_tick() override;
    virtual void DeActivate() override;

public:
    Anim2DPreview();
    ~Anim2DPreview();
};

