#pragma once
#include "singleton.h"

class CCamera;

class CRenderMgr :
	public CSingleton<CRenderMgr>
{
	SINGLETON(CRenderMgr)

private:
	vector<CCamera*>        m_vecCam;

public:
	void RegisterCamera(CCamera* _Cam, int _Idx);

public:
	void init();
	void tick();

private:
	void render();
};

