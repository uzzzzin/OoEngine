#include "pch.h"
#include "CTexture.h"

#include "CDevice.h"

CTexture::CTexture(bool _bEngine)
	: CAsset(ASSET_TYPE::TEXTURE, _bEngine)
	, m_Desc{}
{
}

CTexture::~CTexture()
{
}

int CTexture::Create(UINT _Width, UINT _Height, DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage)
{
	m_Desc.Format = _Format;
	m_Desc.Width = _Width;
	m_Desc.Height = _Height;
	m_Desc.ArraySize = 1;
	m_Desc.BindFlags = _BindFlag;
	m_Desc.MipLevels = 1;
	m_Desc.Usage = _Usage; // CPU
	if(D3D11_USAGE_DYNAMIC == m_Desc.Usage)
	{
		m_Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	}

	// 샘플링
	m_Desc.SampleDesc.Count = 1;
	m_Desc.SampleDesc.Quality = 0;

	// Texture2D 생성
	if (FAILED(DEVICE->CreateTexture2D(&m_Desc, nullptr, &m_Tex2D)))
	{
		return E_FAIL;
	}

	// View 생성
	if (m_Desc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
	{
		DEVICE->CreateDepthStencilView(m_Tex2D.Get(), nullptr, m_DSV.GetAddressOf());
	}
	else
	{
		if (m_Desc.BindFlags & D3D11_BIND_RENDER_TARGET)
		{
			DEVICE->CreateRenderTargetView(m_Tex2D.Get(), nullptr, m_RTV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
		{
			D3D11_SHADER_RESOURCE_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			Desc.Texture2D.MipLevels = 1;
			Desc.Texture2D.MostDetailedMip = 0;
			DEVICE->CreateShaderResourceView(m_Tex2D.Get(), &Desc, m_SRV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
		{
			D3D11_UNORDERED_ACCESS_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
			DEVICE->CreateUnorderedAccessView(m_Tex2D.Get(), &Desc, m_UAV.GetAddressOf());
		}
	}

	CaptureTexture(DEVICE, CONTEXT, m_Tex2D.Get(), m_Image);

	return S_OK;
}

int CTexture::Create(ComPtr<ID3D11Texture2D> _Texture2D)
{
	m_Tex2D = _Texture2D;
	m_Tex2D->GetDesc(&m_Desc);

	// View 뽑아오기
	if (m_Desc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
	{
		DEVICE->CreateDepthStencilView(m_Tex2D.Get(), nullptr, m_DSV.GetAddressOf());
	}
	else
	{
		if (m_Desc.BindFlags & D3D11_BIND_RENDER_TARGET)
		{
			DEVICE->CreateRenderTargetView(m_Tex2D.Get(), nullptr, m_RTV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
		{
			D3D11_SHADER_RESOURCE_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			Desc.Texture2D.MipLevels = 1;
			Desc.Texture2D.MostDetailedMip = 0;
			DEVICE->CreateShaderResourceView(m_Tex2D.Get(), &Desc, m_SRV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
		{
			D3D11_UNORDERED_ACCESS_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
			DEVICE->CreateUnorderedAccessView(m_Tex2D.Get(), &Desc, m_UAV.GetAddressOf());
		}
	}

	CaptureTexture(DEVICE, CONTEXT, m_Tex2D.Get(), m_Image);

	return S_OK;
}

int CTexture::CreateAtlas(vector<Ptr<CTexture>> _vecTex, Vec2 _unitSize, UINT _Width, UINT _Height,
	DXGI_FORMAT _Format, UINT _BindFlag, D3D11_USAGE _Usage)
{	
	// ------------------------------------------------------
	// 픽셀 데이터 만들기
	// ------------------------------------------------------
	
	// 1. 커다란 바탕 텍스쳐 (픽셀 배열) 만들기 (아틀라스 텍스쳐 용도)
	vector<uint32_t> atlasPixels;
	//atlasPixels.resize(_Width * _Height, 0x00000000); // 전부 투명으로 초기화
	
	// 2. 텍스쳐의 픽셀을 한 줄 씩 복사해서 커다란 바탕 텍스쳐에 붙이기
	for (int i = 0; i < _vecTex.size(); ++i) // (몇 개를 붙일 지)
	{
		// 텍스쳐의 데이터
		const Image* img = _vecTex[i]->GetImage();

		for(int k = 0; k < _unitSize.y; ++k) // 세로로 몇 번 읽을건지
		{
			uint8_t* YStart = img->pixels + k * img->rowPitch; // (k)세로줄 기준 시작 주소
			tPixel* pPixel = (tPixel*)YStart; // (픽셀 단위로 읽기 위해 형변환)

			for (int j = 0; j < _unitSize.x; ++j) // 가로 한 줄 씩 읽는
			{
				tPixel px = pPixel[j]; // (j, YStart) pixel 값
				atlasPixels.push_back(px);
			}
		}
		
	}

	// ------------------------------------------------------
	// 픽셀 데이터 이용해서 텍스쳐 생성하기
	// ------------------------------------------------------

	m_Desc.Format = _Format;
	m_Desc.Width = _Width;
	m_Desc.Height = _Height;
	m_Desc.ArraySize = 1;
	m_Desc.BindFlags = _BindFlag;
	m_Desc.MipLevels = 1;
	m_Desc.Usage = _Usage; // CPU
	if (D3D11_USAGE_DYNAMIC == m_Desc.Usage)
	{
		m_Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	}

	// 샘플링
	m_Desc.SampleDesc.Count = 1;
	m_Desc.SampleDesc.Quality = 0;

	// 픽셀 데이터를 초기 데이터로 지정
	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = atlasPixels.data();
	initData.SysMemPitch = _Width * sizeof(uint32_t);   // 한 줄 바이트 수
	initData.SysMemSlicePitch = 0;

	// Texture2D 생성
	if (FAILED(DEVICE->CreateTexture2D(&m_Desc, &initData, &m_Tex2D)))
	{
		return E_FAIL;
	}

	// View 생성
	if (m_Desc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
	{
		DEVICE->CreateDepthStencilView(m_Tex2D.Get(), nullptr, m_DSV.GetAddressOf());
	}
	else
	{
		if (m_Desc.BindFlags & D3D11_BIND_RENDER_TARGET)
		{
			DEVICE->CreateRenderTargetView(m_Tex2D.Get(), nullptr, m_RTV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
		{
			D3D11_SHADER_RESOURCE_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			Desc.Texture2D.MipLevels = 1;
			Desc.Texture2D.MostDetailedMip = 0;
			DEVICE->CreateShaderResourceView(m_Tex2D.Get(), &Desc, m_SRV.GetAddressOf());
		}

		if (m_Desc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
		{
			D3D11_UNORDERED_ACCESS_VIEW_DESC Desc = {};
			Desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
			DEVICE->CreateUnorderedAccessView(m_Tex2D.Get(), &Desc, m_UAV.GetAddressOf());
		}
	}

	CaptureTexture(DEVICE, CONTEXT, m_Tex2D.Get(), m_Image);

	return S_OK;
}

int CTexture::SaveToFile(const wstring& _strFileName)
{
	wstring fullPath = CPathMgr::GetContentPath();
	fullPath += _strFileName;

	wstring ext = _strFileName;
	size_t pos = ext.rfind(L'.');

	if (pos == wstring::npos)
	{
		MessageBox(nullptr, L"저장하려는 텍스쳐 이름이 올바르지 않습니다." , L"Texture Save Failed..!", MB_OK);
		return E_FAIL;
	}

	ext = ext.substr(pos); // 확장자만 (ex : .png)

	HRESULT hr = E_FAIL;

	if (ext == L".dds" || ext == L".DDS")
	{
		hr = SaveToDDSFile(m_Image.GetImages(), m_Image.GetImageCount(), m_Image.GetMetadata(), DDS_FLAGS_NONE, fullPath.c_str());
	}
	else // png, bmp, jpg, jpeg
	{
		GUID container = GUID_ContainerFormatPng; // 확장자가 올바르지 않다면 기본값인 png로 저장

		if (ext == L".jpg" || ext == L".JPG" || ext == L".jpeg" || ext == L".JPEG")
		{
			container = GUID_ContainerFormatJpeg;
		}
		else if (ext == L".bmp" || ext == L".BMP")
		{
			container = GUID_ContainerFormatBmp;
		}

		hr = SaveToWICFile(*GetImage(), WIC_FLAGS_NONE, container, fullPath.c_str());
	}

	if (S_OK == hr)
	{
		MessageBox(nullptr, L"텍스쳐 저장 성공!", L"Texture Save Success!!!!!!", MB_OK);
		return S_OK;
	}
	else
	{
		MessageBox(nullptr, L"텍스쳐 저장 실패........", L"Texture Save Failed!!!!!!", MB_OK);
		return E_FAIL;
	}
}

int CTexture::Load(const wstring& _strFilePath)
{
	wchar_t szExt[20] = {};
	_wsplitpath_s(_strFilePath.c_str(), nullptr, 0, nullptr, 0, nullptr, 0, szExt, 20);

	HRESULT hr = E_FAIL;

	if (!wcscmp(szExt, L".dds") || !wcscmp(szExt, L".DDS"))
	{
		hr = LoadFromDDSFile(_strFilePath.c_str(), DDS_FLAGS_NONE, nullptr, m_Image);
	}

	else if (!wcscmp(szExt, L".tga") || !wcscmp(szExt, L".TGA"))
	{
		hr = LoadFromTGAFile(_strFilePath.c_str(), nullptr, m_Image);
	}

	else
	{
		// png, bmp, jpg, jpeg
		hr = LoadFromWICFile(_strFilePath.c_str(), WIC_FLAGS_NONE, nullptr, m_Image);
	}

	if (FAILED(hr))
	{
		MessageBox(nullptr, L"텍스쳐 로딩 실패", L"텍스쳐 로딩 실패", MB_OK);
		return E_FAIL;
	}

	// 1. ID3D11Texture2D 객체 생성
	// ScratchImage 에 있는 데이터를 ID3D11Texture2D 객체로 전달
	// 2. ID3D11Texture2D 를 이용한 ShaderResourceView 만들기
	hr = CreateShaderResourceView(DEVICE   // 위 과정을 한번에 하는 함수
		, m_Image.GetImages()
		, m_Image.GetImageCount()
		, m_Image.GetMetadata()
		, m_SRV.GetAddressOf());

	if (FAILED(hr))
	{
		MessageBox(nullptr, L"ShaderResourceView 생성 실패", L"텍스쳐 로딩 실패", MB_OK);
		return E_FAIL;
	}

	// CreateShaderResourceView() 로는 Texture2D를 뽑을 수 없음.
	// 그래서 역으로 만들어진 ShaderResourceView 를 이용해서 생성된 ID3D11Texture2D 객체를 알아낸다.
	m_SRV->GetResource((ID3D11Resource**)m_Tex2D.GetAddressOf());

	// ID3D11Texture2D 객체를 통해서 생성될때 사용된 옵션(DESC) 정보를 가져온다.
	m_Tex2D->GetDesc(&m_Desc);

	return S_OK;
}

void CTexture::Clear(int _RegisterNum)
{
	ID3D11ShaderResourceView* pSRV = nullptr;

	CONTEXT->VSSetShaderResources(_RegisterNum, 1, &pSRV);
	CONTEXT->HSSetShaderResources(_RegisterNum, 1, &pSRV);
	CONTEXT->DSSetShaderResources(_RegisterNum, 1, &pSRV);
	CONTEXT->GSSetShaderResources(_RegisterNum, 1, &pSRV);
	CONTEXT->PSSetShaderResources(_RegisterNum, 1, &pSRV);
}

void CTexture::Clear_CS_SRV(int _RegisterNum)
{
	ID3D11ShaderResourceView* pSRV = nullptr;
	CONTEXT->CSSetShaderResources(_RegisterNum, 1, &pSRV);
}

void CTexture::Clear_CS_UAV(int _RegisterNum)
{
	ID3D11UnorderedAccessView* pUAV = nullptr;
	CONTEXT->CSSetUnorderedAccessViews(_RegisterNum, 1, &pUAV, nullptr);
}

void CTexture::UpdateData(int _RegisterNum)
{
	CONTEXT->VSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->HSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->DSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->GSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
	CONTEXT->PSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
}

void CTexture::UpdateData_CS_SRV(int _RegisterNum)
{
	CONTEXT->CSSetShaderResources(_RegisterNum, 1, m_SRV.GetAddressOf());
}

void CTexture::UpdateData_CS_UAV(int _RegisterNum)
{
	CONTEXT->CSSetUnorderedAccessViews(_RegisterNum, 1, m_UAV.GetAddressOf(), nullptr);
}

tPixel* CTexture::GetPixels()
{
	if (nullptr == m_Image.GetPixels())
	{
		CaptureTexture(DEVICE, CONTEXT, m_Tex2D.Get(), m_Image);
	}

	return (tPixel*)m_Image.GetPixels();
}