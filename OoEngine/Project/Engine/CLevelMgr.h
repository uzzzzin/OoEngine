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

private:
    // TaskMgr를 통해서만 Level Change됨.
    void ChangeLevel(CLevel* _NextLevel);

public:
    void init();
    void tick();

    friend class CTaskMgr;
};

