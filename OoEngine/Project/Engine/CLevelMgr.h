#pragma once
#include "singleton.h"

class CLevel;

class CLevelMgr :
	public CSingleton<CLevelMgr>
{
	SINGLETON(CLevelMgr)

private:
    CLevel* m_CurLevel;

public:
    CLevel* GetCurLevel() { return m_CurLevel; }

    // юс╫ц
    void CreatePrefab();

public:
    void init();
    void tick();
};

