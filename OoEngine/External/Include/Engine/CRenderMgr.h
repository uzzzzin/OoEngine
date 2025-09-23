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
	void(CRenderMgr::* Render_Func)(void); // Editor,Play 렌더 함수 포인터 변수

	vector<CCamera*>        m_vecCam;
	CCamera*				m_EditorCam;
	vector<CLight2D*>		m_vecLight2DGO; // Light2D GO를 담고 있어요
	CStructuredBuffer*		m_Light2DBuffer; // Light2D용 SB

	// Debug Obj
	list<tDebugShapeInfo>   m_debugShapeInfoList;
	CGameObject*			m_debugGO;
	bool                    m_debugOption;

	Ptr<CTexture>			m_RenderTargetCopyTex;

public:
	void RegisterCamera(CCamera* _Cam, int _Idx);
	vector<CCamera*>& GetRegisteredCamera() { return m_vecCam; }
	void RegisterEditorCamera(CCamera* _EditorCam) { m_EditorCam = _EditorCam; }
	void ClearRegisterCamera() { m_vecCam.clear(); }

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

	void ChangeRenderMode(RENDER_MODE _Mode)
	{
		RENDER_MODE::PLAY == _Mode ? Render_Func = &CRenderMgr::render_play : Render_Func = &CRenderMgr::render_editor;
	}

private:
	void render();
	void render_debug();
	
	void render_play();
	void render_editor();

	void UpdateData(); // Light2D SB Data Binding
	void ClearData() { m_vecLight2DGO.clear(); } 
};