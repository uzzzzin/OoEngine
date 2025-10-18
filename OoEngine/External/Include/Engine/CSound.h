#pragma once
#include "CAsset.h"
#include "CSoundMgr.h"

// 사운드 애셋 하나가 여러군데에서 재생될 수 있고 --> 각각의 채널로 관리
// 채널들은 ListChannel로 관리하는 구조

class CSound :
    public CAsset
{
public:
    FMOD::Sound*            m_Sound; // 재생 가능한 실제 사운드 객체
    
    // Channel : 재생중인 사운드를 1개 담당하는 객체
    list<FMOD::Channel*>    m_listChannel; // 사운드가 재생되고 있는 채널들

public:
    // roopCount : 0(무한 반복), volume : 0 ~ 1, overlap : Sound끼리 중첩 가능한지
    int play(int _roopCount, float _volume = 1.f, bool _bOverlap = false);
    void stop();

    void SetVolume(float _volume, int _channelIdx);

private:
    void RemoveChannel(FMOD::Channel* _pTargetChannel);

    // 사운드 재생 중일 때 사운드 관련 이벤트가 발생하면 FMOD가 콜백을 호출할 수 있도록
    friend FMOD_RESULT CHANNEL_CALLBACK(FMOD_CHANNELCONTROL* channelcontrol, FMOD_CHANNELCONTROL_TYPE controltype,
        FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, void* commanddata1, void* commanddata2);

public:
    virtual int Save(const wstring& _FilePath) override { return S_OK; }
    virtual int Load(const wstring& _FilePath) override;

    CLONE_DISABLE(CSound);
public:
    CSound();
    ~CSound();
};

