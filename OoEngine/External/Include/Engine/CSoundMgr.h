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
};

