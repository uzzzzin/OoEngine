#include "pch.h"
#include "CSoundMgr.h"

CSoundMgr::CSoundMgr()
	: m_FMODSystem(nullptr)
{

}

CSoundMgr::~CSoundMgr()
{
	if (nullptr != m_FMODSystem)
	{
		m_FMODSystem->release();
		m_FMODSystem = nullptr;
	}
}

void CSoundMgr::init()
{
	FMOD::System_Create(&m_FMODSystem);
	assert(m_FMODSystem);

	// 32는 채널 개수
	m_FMODSystem->init(32, FMOD_DEFAULT, nullptr);
}

void CSoundMgr::tick()
{
	m_FMODSystem->update();
}
