#pragma once
#include "singleton.h"

#include <FMOD/fmod.h>
#include <FMOD/fmod.hpp>
#include <FMOD/fmod_codec.h>

#ifdef _DEBUG
#pragma comment(lib, "FMOD/fmodL_vc.lib")
#else
#pragma comment(lib, "FMOD/fmod_vc.lib")
#endif

class CSoundMgr :
	public CSingleton<CSoundMgr>
{
	SINGLETON(CSoundMgr)

private:
	FMOD::System* m_FMODSystem; // FMOD °ü¸®ÀÚ

public:
	FMOD::System* GetFMODSystem() { return m_FMODSystem; }
public:
	void init();
	void tick();
};