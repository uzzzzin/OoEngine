#pragma once

class CConstBuffer;

class CDevice
	: public CSingleton<CDevice>
{
	SINGLETON(CDevice);

private:
	ComPtr<ID3D11Device>			m_Device;
	ComPtr<ID3D11DeviceContext>		m_Context;
	
	ComPtr<IDXGISwapChain>			m_SwapChain; // Ω∫û∆√º¿Œ

	HWND							m_RenderWnd;
	Vec2							m_RenderResolution;

	// OM(OutputMergeState)
	ComPtr<ID3D11Texture2D>			m_RTTex;     // ∑ª¥ı≈∏∞Ÿ ≈ÿΩ∫√ƒ
	ComPtr<ID3D11RenderTargetView>	m_RTView;    // ∑ª¥ı≈∏∞Ÿ ∫‰

	ComPtr<ID3D11Texture2D>			m_DSTex;	 // âXΩ∫Ω∫≈ŸΩ« ≈ÿΩ∫√ƒ	
	ComPtr<ID3D11DepthStencilView>	m_DSView;	 // âXΩ∫Ω∫≈ŸΩ« ∫‰

	CConstBuffer*					m_arrCB[(UINT)CB_TYPE::END];

public:
	int init(HWND _hWnd, Vec2 _Resolution);

	void ClearRenderTarget(float(&Color)[4]);
	void Present();

	ID3D11Device*			GetDevice() const { return m_Device.Get(); }
	ID3D11DeviceContext*	GetContext() { return m_Context.Get(); }
	CConstBuffer*			GetConstBuffer(CB_TYPE _type) { return m_arrCB[(UINT)_type]; }
	Vec2 GetRenderResolution() { return m_RenderResolution; }

public:
	int CreateSwapChain();
	int CreateTargetView();
	int CreateConstBuffer();
};

