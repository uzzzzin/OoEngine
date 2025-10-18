#include "pch.h"
#include "CSound.h"

// 함수 전방선언
FMOD_RESULT CHANNEL_CALLBACK(FMOD_CHANNELCONTROL* channelcontrol, FMOD_CHANNELCONTROL_TYPE controltype,
	FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, void* commanddata1, void* commanddata2);

CSound::CSound()
	: CAsset(ASSET_TYPE::SOUND, false)
	, m_Sound(nullptr)
{
}

CSound::~CSound()
{
	if (nullptr != m_Sound)
	{
		FMOD_RESULT result = m_Sound->release();

		assert(FMOD_OK == result);

		m_Sound = nullptr;
	}
}

int CSound::play(int _roopCount, float _volume, bool _bOverlap)
{
	if (_roopCount <= -1)
	{
		assert(nullptr);
	}

	// 재생되고 있는 채널이 있는데, 중복재생을 허용하지 않았다 -> 재생 안함
	if (false == _bOverlap && !m_listChannel.empty())
	{
		return E_FAIL;
	}

	_roopCount -= 1;

	FMOD::Channel* pChannel = nullptr;
	// Sound 객체를 실제로 재생해 Channel을 만들어 반환하는 함수임.
	CSoundMgr::GetInst()->GetFMODSystem()->playSound(m_Sound, nullptr, false, &pChannel);

	// 재생 실패
	if (nullptr == pChannel)
		return E_FAIL;

	// 채널에 Sound 세팅
	pChannel->setVolume(_volume);

	pChannel->setCallback(CHANNEL_CALLBACK);
	pChannel->setUserData(this);

	pChannel->setMode(FMOD_LOOP_NORMAL);
	pChannel->setLoopCount(_roopCount);

	m_listChannel.push_back(pChannel);

	int iIdx = -1;
	pChannel->getIndex(&iIdx);

	return iIdx;
}

void CSound::stop()
{
	list<FMOD::Channel*>::iterator iter;

	while (!m_listChannel.empty())
	{
		iter = m_listChannel.begin();
		(*iter)->stop();
	}
}

void CSound::SetVolume(float _volume, int _channelIdx)
{
	list<FMOD::Channel*>::iterator iter = m_listChannel.begin();

	// 리스트 순회해서 해당 채널 인덱스의 볼륨을 조절
	int iIdx = -1;
	for (; iter != m_listChannel.end(); ++iter)
	{
		(*iter)->getIndex(&iIdx);
		if (_channelIdx == iIdx)
		{
			(*iter)->setVolume(_volume);
			return;
		}
	}
}

void CSound::RemoveChannel(FMOD::Channel* _pTargetChannel)
{
	list<FMOD::Channel*>::iterator iter = m_listChannel.begin();

	// 리스트 순회해서 해당 채널을 찾아 지움
	for (; iter != m_listChannel.end(); ++iter)
	{
		if (*iter == _pTargetChannel)
		{
			m_listChannel.erase(iter);
			return;
		}
	}
}

int CSound::Load(const wstring& _FilePath)
{
	string path = ToString(_FilePath);

	if (FMOD_OK != CSoundMgr::GetInst()->GetFMODSystem()->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &m_Sound))
	{
		assert(nullptr);
	}

	return S_OK;
}

FMOD_RESULT CHANNEL_CALLBACK(FMOD_CHANNELCONTROL* channelcontrol, FMOD_CHANNELCONTROL_TYPE controltype,
	FMOD_CHANNELCONTROL_CALLBACK_TYPE callbacktype, void* commanddata1, void* commanddata2)
{
	FMOD::Channel* cppchannel = (FMOD::Channel*)channelcontrol;
	CSound* pSound = nullptr;

	switch (controltype)
	{
		// 사운드 재생이 끝났을 때
	case FMOD_CHANNELCONTROL_CALLBACK_END:
	{
		cppchannel->getUserData((void**)&pSound);
		pSound->RemoveChannel(cppchannel);
	}
	break;
	}

	return FMOD_OK;
}

