#pragma once

class CConstBuffer;

class CDevice
	: public CSingleton<CDevice>
{
	SINGLETON(CDevice)

private:
	//	Device, DeviceContext 차이
	ComPtr<ID3D11Device>			m_Device;	// dx 리소스 만드는 역할
	ComPtr<ID3D11DeviceContext>		m_Context;  // gpu에 명령 보내서 실제 렌더링 진행.
	
	ComPtr<IDXGISwapChain>			m_SwapChain; // 스왚체인, 렌더타겟 버퍼 들고 았음.

	HWND							m_RenderWnd; // 메인으로 송출되는 윈도우
	Vec2							m_RenderResolution;

	// OM(OutputMergeState)
	ComPtr<ID3D11Texture2D>			m_RTTex;     // Render Target Texture
	ComPtr<ID3D11RenderTargetView>	m_RTView;    // Render Target View

	ComPtr<ID3D11Texture2D>			m_DSTex;	 // Depth Stencil Texture
	ComPtr<ID3D11DepthStencilView>	m_DSView;	 // Depth Stencil View

	CConstBuffer*					m_arrCB[(UINT)CB_TYPE::END]; // Const Buffers .. array

	ComPtr<ID3D11RasterizerState>	m_arrRS[(UINT)RS_TYPE::END]; // Resterizer State
	ComPtr<ID3D11DepthStencilState>	m_arrDS[(UINT)DS_TYPE::END]; // DepthStencil State
	ComPtr<ID3D11BlendState>		m_arrBS[(UINT)BS_TYPE::END]; // Blend State

	ComPtr<ID3D11SamplerState>		m_arrSampler[2];

public:
	int init(HWND _hWnd, Vec2 _Resolution);

	void ClearRenderTarget(float(&Color)[4]);
	void Present();

	ID3D11Device*			GetDevice() const { return m_Device.Get(); }
	ID3D11DeviceContext*	GetContext() { return m_Context.Get(); }
	CConstBuffer*			GetConstBuffer(CB_TYPE _type) { return m_arrCB[(UINT)_type]; } // 공용으로 쓰임
	Vec2 GetRenderResolution() { return m_RenderResolution; }

	ComPtr<ID3D11RasterizerState> GetRSState(RS_TYPE _Type) { return m_arrRS[(UINT)_Type]; }
	ComPtr<ID3D11DepthStencilState> GetDSState(DS_TYPE _Type) { return m_arrDS[(UINT)_Type]; }
	ComPtr<ID3D11BlendState> GetBSState(BS_TYPE _Type) { return m_arrBS[(UINT)_Type]; }

public:
	int CreateSwapChain();
	int CreateTargetView();
	int CreateRasterizerState();
	int CreateDepthStencilState();
	int CreateBlendState();
	int CreateSamplerState();

	int CreateConstBuffer();
};

