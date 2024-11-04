#pragma once
#include "singleton.h"

class CCamera;
class CStructuredBuffer;

class CRenderMgr :
	public CSingleton<CRenderMgr>
{
	SINGLETON(CRenderMgr)

private:
	vector<CCamera*>        m_vecCam;

	CStructuredBuffer*		m_Light2DBuffer; // 2D ±¤¿ø¿ë SB

	// Debug Obj
	list<tDebugShapeInfo>   m_debugShapeInfoList;
	CGameObject*			m_debugGO;
	bool                    m_debugOption;

public:
	void RegisterCamera(CCamera* _Cam, int _Idx);
	void AddDebugShapeInfo(const tDebugShapeInfo& _info) { m_debugShapeInfoList.push_back(_info);}
	void SetDebugOption(bool _OnOff) { m_debugOption = _OnOff; }

	bool IsDebugOption() { return m_debugOption; }

public:
	void init();
	void tick();

private:
	void render();
	void render_debug();
};

