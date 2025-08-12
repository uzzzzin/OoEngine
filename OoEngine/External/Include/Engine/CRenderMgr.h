#pragma once
#include "singleton.h"

#include "CTexture.h"
class CCamera;
class CStructuredBuffer;
class CLight2D;

class CRenderMgr :
	public CSingleton<CRenderMgr>
{
	SINGLETON(CRenderMgr)

private:
	vector<CCamera*>        m_vecCam;

	vector<CLight2D*>		m_vecLight2DGO; // Light2D GO를 담고 있어요
	CStructuredBuffer*		m_Light2DBuffer; // Light2D용 SB

	// Debug Obj
	list<tDebugShapeInfo>   m_debugShapeInfoList;
	CGameObject*			m_debugGO;
	bool                    m_debugOption;

	Ptr<CTexture>			m_RenderTargetCopyTex;

public:
	void RegisterCamera(CCamera* _Cam, int _Idx);
	int RegisterLight2D(CLight2D* _Light2D) // 리턴은 현재 등록된 광원의 인덱스
	{
		m_vecLight2DGO.push_back(_Light2D);
		return m_vecLight2DGO.size() - 1;
	}

	void AddDebugShapeInfo(const tDebugShapeInfo& _info) { m_debugShapeInfoList.push_back(_info);}
	void SetDebugOption(bool _OnOff) { m_debugOption = _OnOff; }

	bool IsDebugOption() { return m_debugOption; }

	void CopyRenderTargetTexture();

public:
	void init();
	void tick();

private:
	void render();
	void render_debug();

	void UpdateData(); // Light2D SB Data Binding
	void ClearData() { m_vecLight2DGO.clear(); } 
};