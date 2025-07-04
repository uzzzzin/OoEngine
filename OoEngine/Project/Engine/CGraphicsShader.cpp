#include "pch.h"
#include "CGraphicsShader.h"

#include "CDevice.h"
#include "CPathMgr.h"

CGraphicsShader::CGraphicsShader()
    : CShader(ASSET_TYPE::GRAPHICS_SHADER)
    , m_Topology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
	, m_RSType(RS_TYPE::CULL_BACK)
	, m_DSType(DS_TYPE::LESS)
	, m_BSType(BS_TYPE::DEFAULT)
	, m_Domain(SHADER_DOMAIN::DOMAIN_MASKED)
{
}

CGraphicsShader::~CGraphicsShader()
{
}

int CGraphicsShader::CreateVertexShader(const wstring& _strFileName, const string& _strFuncName)
{
	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	// HLSL 버텍스 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str(), nullptr
		, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "vs_5_0", D3DCOMPILE_DEBUG, 0
		, m_VSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Vertex Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr,  msg.c_str(), L" Vertex Shader file does not exist !!", MB_OK);
		}

		return E_FAIL;
	}

	// Vertex Shader Create
	DEVICE->CreateVertexShader(m_VSBlob->GetBufferPointer()
		, m_VSBlob->GetBufferSize(), nullptr
		, m_VS.GetAddressOf());

	SET_D3D_DEBUG_NAME(m_VS, GetName() + L"_VS");

	// 정점 구조정보(Layout) 생성
	D3D11_INPUT_ELEMENT_DESC arrElement[3] = {};

	arrElement[0].InputSlot = 0;
	arrElement[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	arrElement[0].SemanticName = "POSITION";
	arrElement[0].SemanticIndex = 0;
	arrElement[0].InstanceDataStepRate = 0;
	arrElement[0].AlignedByteOffset = 0; // GPU랑 공유할 정점 정보들의 현재 위치를 알게 하기 위한 offset
	arrElement[0].Format = DXGI_FORMAT_R32G32B32_FLOAT; // float3

	arrElement[1].InputSlot = 0;
	arrElement[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	arrElement[1].SemanticName = "COLOR";
	arrElement[1].SemanticIndex = 0;
	arrElement[1].InstanceDataStepRate = 0;
	arrElement[1].AlignedByteOffset = 12;
	arrElement[1].Format = DXGI_FORMAT_R32G32B32A32_FLOAT; // float4

	arrElement[2].InputSlot = 0;
	arrElement[2].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	arrElement[2].SemanticName = "TEXCOORD";
	arrElement[2].SemanticIndex = 0;
	arrElement[2].InstanceDataStepRate = 0;
	arrElement[2].AlignedByteOffset = 28;
	arrElement[2].Format = DXGI_FORMAT_R32G32_FLOAT; // float2

	// Layout 생성
	DEVICE->CreateInputLayout(arrElement, 3
		, m_VSBlob->GetBufferPointer()
		, m_VSBlob->GetBufferSize()
		, m_Layout.GetAddressOf());

	SET_D3D_DEBUG_NAME(m_Layout, GetName() + L"_INPUTLAYOUT");

	return S_OK;
}

int CGraphicsShader::CreateHullShader()
{
	//SET_D3D_DEBUG_NAME();
    return 0;
}

int CGraphicsShader::CreateDomainShader()
{
	//SET_D3D_DEBUG_NAME();
    return 0;
}

int CGraphicsShader::CreateGeometryShader()
{
	//SET_D3D_DEBUG_NAME();
    return 0;
}

int CGraphicsShader::CreatePixelShader(const wstring& _strFileName, const string& _strFuncName)
{
	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	// HLSL 픽셀 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str()
		, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "ps_5_0", D3DCOMPILE_DEBUG, 0
		, m_PSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Pixel Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr, msg.c_str(), L"Pixel Shader Compile Failed!!", MB_OK);
		}

		return E_FAIL;
	}

	// Pixel Shader Create
	DEVICE->CreatePixelShader(m_PSBlob->GetBufferPointer()
		, m_PSBlob->GetBufferSize(), nullptr
		, m_PS.GetAddressOf());

	SET_D3D_DEBUG_NAME(m_PS, GetName() + L"_PS");

	//SET_D3D_DEBUG_NAME(CDevice::GetInst()->GetDSState(m_DSType).Get(), GetName() + L"_DS");

	return S_OK;
}

int CGraphicsShader::UpdateData()
{
	CONTEXT->IASetInputLayout(m_Layout.Get());
	CONTEXT->IASetPrimitiveTopology(m_Topology);

	CONTEXT->RSSetState(CDevice::GetInst()->GetRSState(m_RSType).Get());
	CONTEXT->OMSetDepthStencilState(CDevice::GetInst()->GetDSState(m_DSType).Get(), 0);
	CONTEXT->OMSetBlendState(CDevice::GetInst()->GetBSState(m_BSType).Get(), nullptr, 0xffffffff); 
	// 두번째 인자 (현재 nullptr)는 D3D11_BLEND::D3D11_BLEND_BLEND_FACTOR 로 값을 설정했을 때, 직접 소스(RGBA)에 곱해질 계수 값.

	CONTEXT->VSSetShader(m_VS.Get(), nullptr, 0);
	CONTEXT->HSSetShader(m_HS.Get(), nullptr, 0);
	CONTEXT->DSSetShader(m_DS.Get(), nullptr, 0);
	CONTEXT->GSSetShader(m_GS.Get(), nullptr, 0);
	CONTEXT->PSSetShader(m_PS.Get(), nullptr, 0);

	return S_OK;
}
