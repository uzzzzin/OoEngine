#include "pch.h"
#include "CDevice.h"

#include "CConstBuffer.h"
#include "CAssetMgr.h"
#include "CTexture.h"

CDevice::CDevice()
	: m_RenderWnd(nullptr)
	, m_arrCB{}
	, m_arrRS{}
	, m_arrDS{}
	, m_arrBS{}
	, m_arrSampler{}
{

}

CDevice::~CDevice()
{
	Delete_Array(m_arrCB);
}

int CDevice::init(HWND _hWnd, Vec2 _Resolution)
{

	m_RenderWnd = _hWnd;
	m_RenderResolution = _Resolution;

	// Device, DeviceContext 생성, 초기화
	D3D_FEATURE_LEVEL eLevel = D3D_FEATURE_LEVEL_11_0;

	UINT iFlag = 0;

#ifdef _DEBUG
	iFlag = D3D11_CREATE_DEVICE_DEBUG; // 디버깅 중일 때만 메모리 누수 추적 
#endif

	if (FAILED(D3D11CreateDevice(
		nullptr, 
		D3D_DRIVER_TYPE_HARDWARE, 
		nullptr, 
		iFlag,
		nullptr,
		0, 
		D3D11_SDK_VERSION, 
		m_Device.GetAddressOf(), 
		&eLevel, 
		m_Context.GetAddressOf())))
	{
		MessageBox(nullptr, L"Device, Context 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_Device, "M_DEVICE");
	SET_D3D_DEBUG_NAME(m_Context, "M_CONTEXT");

	// 스왚체인 생성 
	if (FAILED(CreateSwapChain()))
	{
		MessageBox(nullptr, L"SwapChain 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_SwapChain, "M_SWAPCHAIN");

	// 렌더타겟, 렌더타겟 뷰, 뎁스스텐실 타겟, 뎁스스텐실 뷰 생성
	if (FAILED(CreateTargetView()))
	{
		MessageBox(nullptr, L"Target 및 View 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	if (FAILED(CreateRasterizerState()))
	{
		MessageBox(nullptr, L"Rasterizer State 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_arrRS[(UINT)RS_TYPE::CULL_BACK], "M_ARRRS[CULL_BACK]");
	SET_D3D_DEBUG_NAME(m_arrRS[(UINT)RS_TYPE::CULL_FRONT], "M_ARRRS[CULL_FRONT]");
	SET_D3D_DEBUG_NAME(m_arrRS[(UINT)RS_TYPE::CULL_NONE], "M_ARRRS[CULL_NONE]");
	SET_D3D_DEBUG_NAME(m_arrRS[(UINT)RS_TYPE::WIRE_FRAME], "M_ARRRS[WIRE_FRAME]");

	if (FAILED(CreateDepthStencilState()))
	{
		MessageBox(nullptr, L"DepthStencil State 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::LESS], "M_ARRDS[LESS]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::LESS_EQUAL], "M_ARRDS[LESS_EQUAL]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::GRATER], "M_ARRDS[GRATER]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::GRATER_EQUAL], "M_ARRDS[GRATER_EQUAL]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::NO_TEST], "M_ARRDS[NO_TEST]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::NO_WRITE], "M_ARRDS[NO_WRITE]");
	SET_D3D_DEBUG_NAME(m_arrDS[(UINT)DS_TYPE::NO_TEST_NO_WRITE], "M_ARRDS[NO_TEST_NO_WRITE]");


	if (FAILED(CreateBlendState()))
	{
		MessageBox(nullptr, L"Blend State 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_arrBS[(UINT)BS_TYPE::DEFAULT], "M_ARRBS[DEFAULT]");
	SET_D3D_DEBUG_NAME(m_arrBS[(UINT)BS_TYPE::ALPHA_BLEND], "M_ARRBS[ALPHA_BLEND]");
	//SET_D3D_DEBUG_NAME(m_arrBS[(UINT)BS_TYPE::ONE_ZERO], "M_ARRBS[ONE_ZERO]");
	SET_D3D_DEBUG_NAME(m_arrBS[(UINT)BS_TYPE::ONE_ONE], "M_ARRBS[ONE_ONE]");

	if (FAILED(CreateSamplerState()))
	{
		MessageBox(nullptr, L"Sampler State 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_arrSampler[0], "M_ARRSAMPLER[0]");
	SET_D3D_DEBUG_NAME(m_arrSampler[1], "M_ARRSAMPLER[1]");

	// ViewPort 설정
	D3D11_VIEWPORT ViewportDesc = {};

	// 깊이 텍스쳐의 저장 깊이
	ViewportDesc.MinDepth = 0;
	ViewportDesc.MaxDepth = 1.f;

	// 윈도우 화면에 보여지는 영역
	ViewportDesc.TopLeftX = 0;
	ViewportDesc.TopLeftY = 0;
	ViewportDesc.Width = m_RenderResolution.x;
	ViewportDesc.Height = m_RenderResolution.y;

	m_Context->RSSetViewports(1, &ViewportDesc);

	// 상수 버퍼 생성
	if (FAILED(CreateConstBuffer()))
	{
		MessageBox(nullptr, L"상수버퍼 생성 실패", L"Device 초기화 실패", MB_OK);
		return E_FAIL;
	}

	SET_D3D_DEBUG_NAME(m_arrCB[(UINT)CB_TYPE::TRANSFORM]->GetCB(), "CONSTBUFFER_TRANSFORM");
	SET_D3D_DEBUG_NAME(m_arrCB[(UINT)CB_TYPE::MATERIAL_CONST]->GetCB(), "CONSTBUFFER_MATERIAL_CONST");
	SET_D3D_DEBUG_NAME(m_arrCB[(UINT)CB_TYPE::ANIM2D_DATA]->GetCB(), "CONSTBUFFER_ANIM2D_DATA");
	SET_D3D_DEBUG_NAME(m_arrCB[(UINT)CB_TYPE::GLOBAL_DATA]->GetCB(), "CONSTBUFFER_GLOBAL_DATA");
	//SET_D3D_DEBUG_NAME(m_arrCB[(UINT)CB_TYPE::ANIMATION]->GetCB(), "CONSTBUFFER_ANIMATION");

	return S_OK;
}

void CDevice::ClearRenderTarget(float(&Color)[4])
{
	//m_Context->ClearRenderTargetView(m_RTView.Get(), Color);
	m_Context->ClearRenderTargetView(m_RTTex->GetRTV().Get(), Color);
	m_Context->ClearDepthStencilView(m_DSTex->GetDSV().Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
}

void CDevice::Present()
{
	m_SwapChain->Present(0, 0);
}

int CDevice::CreateSwapChain()
{
	DXGI_SWAP_CHAIN_DESC Desc = {};

	// SwapChain 이 관리하는 BackBuffer(RenderTarget) 의 구성 정보
	//! 1. 비트 블록 전송 방식
	// BackBuffer 개수를 하나로 유지시킨 채, 윈도우에 출력할 때 BackBuffer의 데이터를 복사해오는 방식.
	// 윈도우와 스왚체인이 별개로 동작하는 것이기에 프레임을 고정시키지 않아도 됨.
	
	//! 2. 대칭 이동 프레젠테이션 방식
	// BackBuffer 개수는 두개(그 이상도 가능?) 윈도우에 출력할 때는 BackBuffer의 데이터를 참조하도록 하고 (BackBuffer의 포인터를 윈도우에게 전달),
	// 동시에 다른 여분의 BackBuffer에 렌더할 내용을 담는다. (Fliping)
	// 무조건 현재 프로그램의 프레임(FPS)이 모니터의 갱신 비율로 고정되어야 함. (V-Sync)

	Desc.BufferCount = 1; // BackBuffer 개수 (FrontBuffer 포함XXXXXX)
	Desc.BufferDesc.Width = (UINT)m_RenderResolution.x;
	Desc.BufferDesc.Height = (UINT)m_RenderResolution.y;
	Desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_SHADER_INPUT;
	Desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	Desc.BufferDesc.RefreshRate.Denominator = 1;
	Desc.BufferDesc.RefreshRate.Numerator = 60;
	Desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	Desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	Desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD; // 비트 블록 전송 방식
	Desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
	Desc.SampleDesc.Count = 1;
	Desc.SampleDesc.Quality = 0;

	// SwapChain 이 화면을 띄울 때 출력할 window 정보
	Desc.Windowed = true; // 창모드
	Desc.OutputWindow = m_RenderWnd; // SwapChain 의 출력 윈도우 지정


	// 스왚체인 생성기능을 가지고 있는 Factory 에 접근한다.
	ComPtr<IDXGIDevice>		pIdxgiDevice = nullptr;
	ComPtr<IDXGIAdapter>	pAdapter = nullptr;
	ComPtr<IDXGIFactory>	pFactory = nullptr;

	m_Device->QueryInterface(__uuidof(IDXGIDevice), (void**)pIdxgiDevice.GetAddressOf());
	pIdxgiDevice->GetParent(__uuidof(IDXGIAdapter), (void**)pAdapter.GetAddressOf());
	pAdapter->GetParent(__uuidof(IDXGIFactory), (void**)pFactory.GetAddressOf());

	// SwapChain 생성
	if (FAILED(pFactory->CreateSwapChain(m_Device.Get(), &Desc, m_SwapChain.GetAddressOf())))
	{
		return E_FAIL;
	}

	// 전역 데이터에 렌더링 해상도 기록
	g_GlobalData.g_RenderResolution = m_RenderResolution;

	return S_OK;
}

int CDevice::CreateTargetView()
{
	ComPtr<ID3D11Texture2D> Tex2D = nullptr;

	// 렌더타겟 텍스쳐를 스왚체인으로부터 얻어오기
	m_SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)Tex2D.GetAddressOf());
	
	// 엔진 전용 RenderTarget Texture로 변경
	m_RTTex = CAssetMgr::GetInst()->CreateTexture(L"RenderTargetTex", Tex2D);

	// DepthStencil Texture 만들기
	m_DSTex = CAssetMgr::GetInst()->CreateTexture(L"DepthStencilTex",(UINT)m_RenderResolution.x,(UINT)m_RenderResolution.y,
						DXGI_FORMAT_D24_UNORM_S8_UINT, D3D11_BIND_DEPTH_STENCIL, D3D11_USAGE_DEFAULT);

	// OM(Output Merge State) 에 RenderTargetView, DepthStencilView을 전달
	//m_Context->OMSetRenderTargets(1, m_RTTex->GetRTV().GetAddressOf(), m_DSTex->GetDSV().Get());
	// RenderMgr에서 렌더 시작할 때 매번 지정하는 구조로 변경되어있음. (ImGui의 출력타겟 변경을 되돌려놓기 위함)

	return S_OK;
}

int CDevice::CreateRasterizerState()
{
	// 기본값이 CULL_BACK이기 때문에,
	// RasterizerState가 지정되어 있지 않으면, 자동으로 CULL_BACK으로 처리됨.
	m_arrRS[(UINT)RS_TYPE::CULL_BACK] = nullptr;

	D3D11_RASTERIZER_DESC tDesc = {};
	HRESULT result = S_OK;
	
	tDesc.FillMode = D3D11_FILL_SOLID;             // 실선 렌더링 (Solid Fill)
	tDesc.CullMode = D3D11_CULL_BACK;              // 뒷면 컬링 기본값
	tDesc.FrontCounterClockwise = FALSE;           // 시계방향이 앞면 (정방향)
	tDesc.DepthClipEnable = TRUE;                  // Z clip 사용
	tDesc.ScissorEnable = FALSE;
	tDesc.MultisampleEnable = FALSE;
	tDesc.AntialiasedLineEnable = FALSE;
	tDesc.DepthBias = 0;
	tDesc.DepthBiasClamp = 0.0f;
	tDesc.SlopeScaledDepthBias = 0.0f;
	result = DEVICE->CreateRasterizerState(&tDesc, m_arrRS[(UINT)RS_TYPE::CULL_BACK].GetAddressOf());
	if (FAILED(result))
		return E_FAIL;

	tDesc.CullMode = D3D11_CULL_FRONT;
	tDesc.FillMode = D3D11_FILL_SOLID;
	result = DEVICE->CreateRasterizerState(&tDesc, m_arrRS[(UINT)RS_TYPE::CULL_FRONT].GetAddressOf());
	if (FAILED(result))
		return E_FAIL;

	tDesc.CullMode = D3D11_CULL_NONE;
	tDesc.FillMode = D3D11_FILL_SOLID;
	result = DEVICE->CreateRasterizerState(&tDesc, m_arrRS[(UINT)RS_TYPE::CULL_NONE].GetAddressOf());
	if (FAILED(result))
		return E_FAIL;

	tDesc.CullMode = D3D11_CULL_NONE;
	tDesc.FillMode = D3D11_FILL_WIREFRAME;
	result = DEVICE->CreateRasterizerState(&tDesc, m_arrRS[(UINT)RS_TYPE::WIRE_FRAME].GetAddressOf());
	if (FAILED(result))
		return E_FAIL;

	return S_OK;
}

int CDevice::CreateDepthStencilState()
{
	HRESULT hr = S_OK;
	D3D11_DEPTH_STENCIL_DESC tDesc = {};

	// Less
	// 미설정시의 Default가 Less라 미설정함.
	//m_arrDS[(UINT)DS_TYPE::LESS] = nullptr; // 작은 게 통과, 깊이 기록 ㅇ

	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_LESS;        // 기본 비교 함수 = Less
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	tDesc.StencilEnable = false;
	tDesc.StencilReadMask = D3D11_DEFAULT_STENCIL_READ_MASK;
	tDesc.StencilWriteMask = D3D11_DEFAULT_STENCIL_WRITE_MASK;
	// Stencil 부분은 무시됨 (StencilEnable = false이므로)
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::LESS].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	// Less Equal
	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL; // 작거나 같으면 통과
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; // 깊이 기록 ㅇ
	tDesc.StencilEnable = false;

	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::LESS_EQUAL].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	// Greater
	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_GREATER; // 더 멀면 통과
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; // 깊이 기록 ㅇ
	tDesc.StencilEnable = false;
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::GRATER].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	// Greater Equal
	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL; // 더 멀거나 같으면 통과
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; // 깊이 기록 ㅇ
	tDesc.StencilEnable = false;
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::GRATER_EQUAL].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	// No Test
	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_ALWAYS; // 깊이 테스트 x 무조건 통과
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; // 깊이 기록 ㅇ
	tDesc.StencilEnable = false;
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::NO_TEST].GetAddressOf());

	// No Write
	tDesc.DepthEnable = true;
	tDesc.DepthFunc = D3D11_COMPARISON_LESS; // 깊이 테스트 ㅇ
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; // 깊이 기록 x
	tDesc.StencilEnable = false;
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::NO_WRITE].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	// No Test No Write
	tDesc.DepthEnable = false; // 깊이 테스트, 기록을 아예 진행하지 않을거라 깊이 기능 자체를 꺼버림
	tDesc.DepthFunc = D3D11_COMPARISON_ALWAYS; // 깊이 테스트 x  무조건 통과
	tDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; // 깊이 기록 x
	tDesc.StencilEnable = false;
	hr = DEVICE->CreateDepthStencilState(&tDesc, m_arrDS[(UINT)DS_TYPE::NO_TEST_NO_WRITE].GetAddressOf());
	if (FAILED(hr)) return E_FAIL;

	return S_OK;
}

int CDevice::CreateBlendState()
{
	D3D11_BLEND_DESC tDesc = {};
	//m_arrBS[(UINT)BS_TYPE::DEFAULT] = nullptr;

	tDesc.AlphaToCoverageEnable = false;
	tDesc.IndependentBlendEnable = false;
	tDesc.RenderTarget[0].BlendEnable = false;

	tDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	tDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

	tDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
	tDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	tDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;

	DEVICE->CreateBlendState(&tDesc, m_arrBS[(UINT)BS_TYPE::DEFAULT].GetAddressOf());

	// TODO: 추후 RenderTarget별 BlendState Desc 수정.
	//tDesc.IndependentBlendEnable = true; // 렌더타겟들이 각각 다른 블렌딩 설정을 할 때 true.

	// AlphaBlend
	tDesc.AlphaToCoverageEnable = false;
	tDesc.IndependentBlendEnable = false; // 2D 때는 단일 렌더타겟으로 할 것이라 해당 옵션 false.

	tDesc.RenderTarget[0].BlendEnable = true;
	// 블렌딩 방식
	tDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	tDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	// 불랜딩 계수
	tDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	tDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	tDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	// 알파끼리의 혼합식
	tDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;

	DEVICE->CreateBlendState(&tDesc, m_arrBS[(UINT)BS_TYPE::ALPHA_BLEND].GetAddressOf());

	// Alpha To Coverage
	tDesc.AlphaToCoverageEnable = true;
	tDesc.IndependentBlendEnable = false; // 2D 때는 단일 렌더타겟으로 할 것이라 해당 옵션 false.

	tDesc.RenderTarget[0].BlendEnable = true;
	// 블렌딩 방식
	tDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	tDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	// 불랜딩 계수
	tDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	tDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	tDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	// 알파끼리의 혼합식
	tDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;

	DEVICE->CreateBlendState(&tDesc, m_arrBS[(UINT)BS_TYPE::ALPHA_TO_COVERAGE].GetAddressOf());

	// One-One
	tDesc.AlphaToCoverageEnable = true;
	tDesc.IndependentBlendEnable = false;
	//tDesc.AlphaToCoverageEnable = true;
	//tDesc.IndependentBlendEnable = true;

	tDesc.RenderTarget[0].BlendEnable = true;
	tDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	tDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;

	tDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	tDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	tDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;

	tDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	DEVICE->CreateBlendState(&tDesc, m_arrBS[(UINT)BS_TYPE::ONE_ONE].GetAddressOf());

	return S_OK;
}

int CDevice::CreateSamplerState()
{
	D3D11_SAMPLER_DESC tDesc = {};

	tDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.Filter = D3D11_FILTER_ANISOTROPIC;

	tDesc.MinLOD = 0;
	tDesc.MaxLOD = 1;

	DEVICE->CreateSamplerState(&tDesc, m_arrSampler[0].GetAddressOf());

	tDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	tDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;

	tDesc.MinLOD = 0;
	tDesc.MaxLOD = 1;

	DEVICE->CreateSamplerState(&tDesc, m_arrSampler[1].GetAddressOf());

	CONTEXT->VSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());
	CONTEXT->HSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());
	CONTEXT->DSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());
	CONTEXT->GSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());
	CONTEXT->PSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());
	CONTEXT->CSSetSamplers(0, 1, m_arrSampler[0].GetAddressOf());

	CONTEXT->VSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());
	CONTEXT->HSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());
	CONTEXT->DSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());
	CONTEXT->GSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());
	CONTEXT->PSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());
	CONTEXT->CSSetSamplers(1, 1, m_arrSampler[1].GetAddressOf());

	return S_OK;
}

int CDevice::CreateConstBuffer()
{
	m_arrCB[(UINT)CB_TYPE::TRANSFORM] = new CConstBuffer(CB_TYPE::TRANSFORM);
	m_arrCB[(UINT)CB_TYPE::TRANSFORM]->Create(sizeof(tTransformConstBuffer));

	m_arrCB[(UINT)CB_TYPE::MATERIAL_CONST] = new CConstBuffer(CB_TYPE::MATERIAL_CONST);
	m_arrCB[(UINT)CB_TYPE::MATERIAL_CONST]->Create(sizeof(tMaterialConstBuffer));

	m_arrCB[(UINT)CB_TYPE::ANIM2D_DATA] = new CConstBuffer(CB_TYPE::ANIM2D_DATA);
	m_arrCB[(UINT)CB_TYPE::ANIM2D_DATA]->Create(sizeof(tAnimData2D));

	m_arrCB[(UINT)CB_TYPE::GLOBAL_DATA] = new CConstBuffer(CB_TYPE::GLOBAL_DATA);
	m_arrCB[(UINT)CB_TYPE::GLOBAL_DATA]->Create(sizeof(tGlobalData));

	//m_arrCB[(UINT)CB_TYPE::ANIMATION] = new CConstBuffer(CB_TYPE::ANIMATION);
	//m_arrCB[(UINT)CB_TYPE::ANIMATION]->Create(sizeof(tGlobalData));

	return S_OK;
}
