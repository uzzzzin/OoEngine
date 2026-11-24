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
	// 임시 객체
	ComPtr<ID3D11VertexShader> tempVS;
	ComPtr<ID3DBlob> tempVSBlob;
	ComPtr<ID3D11InputLayout> tempInputLayout;

	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	m_ErrBlob.Reset();

	// HLSL 버텍스 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str(), nullptr
		, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "vs_5_0", D3DCOMPILE_DEBUG, 0
		, tempVSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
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
	HRESULT hr = DEVICE->CreateVertexShader(tempVSBlob->GetBufferPointer()
		, tempVSBlob->GetBufferSize(), nullptr
		, tempVS.GetAddressOf());


	if (FAILED(hr))
		return E_FAIL;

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
	hr = DEVICE->CreateInputLayout(arrElement, 3
		, tempVSBlob->GetBufferPointer()
		, tempVSBlob->GetBufferSize()
		, tempInputLayout.GetAddressOf());

	if (FAILED(hr))
		return E_FAIL;

	// HLSL VS 함수 컴파일, VS 생성, Layout 생성이 잘 마무리가 되었을 때
	// 진짜 this Graphics Shader로 갈아끼움
	// 제대로 마무리가 되지 않았다면 기존 것에서 갈아끼우지 않음.
	m_VS = tempVS;
	m_VSBlob = tempVSBlob;
	m_VSFileName = ToString(_strFileName);
	m_VSFunc = _strFuncName;
	m_Layout = tempInputLayout;

	return S_OK;
}

int CGraphicsShader::CreateHullShader(const wstring& _strFileName, const string& _strFuncName)
{
	ComPtr<ID3D11HullShader> tempHS;
	ComPtr<ID3DBlob> tempHSBlob;

	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	m_ErrBlob.Reset();

	// HLSL 헐 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str()
		, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "hs_5_0", D3DCOMPILE_DEBUG, 0
		, tempHSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Hull Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr, msg.c_str(), L"Hull Shader Compile Failed!!", MB_OK);
		}

		return E_FAIL;
	}

	// Hull Shader Create
	HRESULT hr = DEVICE->CreateHullShader(tempHSBlob->GetBufferPointer()
		, tempHSBlob->GetBufferSize(), nullptr
		, tempHS.GetAddressOf());

	if (FAILED(hr))
		return E_FAIL;

	// HLSL 헐 쉐이더 함수 컴파일, 헐 쉐이더 잘 생성되었다면
	// 만들어진걸로 갈아끼움
	// 제대로 생성되지 않았다면, 갈아끼우지 않고 기존 것 유지.
	m_HS = tempHS;
	m_HSBlob = tempHSBlob;
	m_HSFileName = ToString(_strFileName);
	m_HSFunc = _strFuncName;

	return S_OK;
}

int CGraphicsShader::CreateDomainShader(const wstring& _strFileName, const string& _strFuncName)
{
	ComPtr<ID3D11DomainShader> tempDS;
	ComPtr<ID3DBlob> tempDSBlob;

	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	m_ErrBlob.Reset();

	// HLSL 도메인 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str()
		, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "ds_5_0", D3DCOMPILE_DEBUG, 0
		, tempDSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Domain Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr, msg.c_str(), L"Domain Shader Compile Failed!!", MB_OK);
		}

		return E_FAIL;
	}

	// Domain Shader Create
	HRESULT hr = DEVICE->CreateDomainShader(tempDSBlob->GetBufferPointer()
		, tempDSBlob->GetBufferSize(), nullptr
		, tempDS.GetAddressOf());

	if (FAILED(hr))
		return E_FAIL;

	// 도메인 쉐이더 함수 컴파일, 도메일 쉐이더 생성이 잘 되었으면
	// 기존의 것이나 새로운 걸 잘 만듦
	// 과정에 문제가 있었다면 기존의 것 유지
	m_DS = tempDS;
	m_DSBlob = tempDSBlob;
	m_DSFileName = ToString(_strFileName);
	m_DSFunc = _strFuncName;

	return S_OK;
}

int CGraphicsShader::CreateGeometryShader(const wstring& _strFileName, const string& _strFuncName)
{
	ComPtr<ID3D11GeometryShader> tempGS;
	ComPtr<ID3DBlob> tempGSBlob;

	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	m_ErrBlob.Reset();

	// HLSL 지오메트리 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str()
		, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "gs_5_0", D3DCOMPILE_DEBUG, 0
		, tempGSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Geometry Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr, msg.c_str(), L"Geometry Shader Compile Failed!!", MB_OK);
		}

		return E_FAIL;
	}

	// Geometry Shader Create
	HRESULT hr = DEVICE->CreateGeometryShader(tempGSBlob->GetBufferPointer()
		, tempGSBlob->GetBufferSize(), nullptr
		, tempGS.GetAddressOf());

	if (FAILED(hr))
		return E_FAIL;

	// 지오메트리 쉐이더 함수 컴파일, 지오메트리 쉐이더 생성이 잘 되었다면 갈아끼워줌
	// 생성이 제대로 되지 않았다면 폐기
	m_GS = tempGS;
	m_GSBlob = tempGSBlob;
	m_GSFileName = ToString(_strFileName);
	m_GSFunc = _strFuncName;

	return S_OK;
}

int CGraphicsShader::CreatePixelShader(const wstring& _strFileName, const string& _strFuncName)
{
	ComPtr<ID3D11PixelShader> tempPS;
	ComPtr<ID3DBlob> tempPSBlob;

	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;

	m_ErrBlob.Reset();

	// HLSL 픽셀 쉐이더 함수 컴파일 세팅
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str()
		, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "ps_5_0", D3DCOMPILE_DEBUG, 0
		, tempPSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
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
	HRESULT hr = DEVICE->CreatePixelShader(tempPSBlob->GetBufferPointer()
		, tempPSBlob->GetBufferSize(), nullptr
		, tempPS.GetAddressOf());

	if (FAILED(hr))
		return E_FAIL;

	// PS 함수 컴파일, PS 생성이 잘 되었다면 받아옴
	// 잘 되지 않았다면 기존 것과의 변경 없음
	m_PS = tempPS;
	m_PSBlob = tempPSBlob;
	m_PSFileName = ToString(_strFileName);
	m_PSFunc = _strFuncName;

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

int CGraphicsShader::Load(const wstring& _strFilePath)
{
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"rb");

	if (nullptr == pFile)
		return E_FAIL;


	// CShader 공통 데이터
	if (FAILED(LoadShaderData(pFile)))
	{
		fclose(pFile);
		return E_FAIL;
	}

	// Graphics Shader 데이터
	wstring vsFile;
	wstring vsFunc;

	wstring hsFile;
	wstring hsFunc;

	wstring dsFile;
	wstring dsFunc;

	wstring gsFile;
	wstring gsFunc;

	wstring psFile;
	wstring psFunc;

	LoadWString(vsFile, pFile);
	LoadWString(vsFunc, pFile);

	LoadWString(hsFile, pFile);
	LoadWString(hsFunc, pFile);

	LoadWString(dsFile, pFile);
	LoadWString(dsFunc, pFile);

	LoadWString(gsFile, pFile);
	LoadWString(gsFunc, pFile);

	LoadWString(psFile, pFile);
	LoadWString(psFunc, pFile);

	D3D11_PRIMITIVE_TOPOLOGY topology;
	RS_TYPE rsType;
	DS_TYPE dsType;
	BS_TYPE bsType;
	SHADER_DOMAIN domain;

	fread(&topology, sizeof(D3D11_PRIMITIVE_TOPOLOGY), 1, pFile);

	fread(&rsType, sizeof(RS_TYPE), 1, pFile);
	fread(&dsType, sizeof(DS_TYPE), 1, pFile);
	fread(&bsType, sizeof(BS_TYPE), 1, pFile);
	fread(&domain, sizeof(SHADER_DOMAIN), 1, pFile);

	fclose(pFile);

	// 실제 Shader 복원
	if (!vsFile.empty())
	{
		if (FAILED(CreateVertexShader(vsFile, ToString(vsFunc))))
			return E_FAIL;
	}

	if (!hsFile.empty())
	{
		if (FAILED(CreateHullShader(hsFile, ToString(hsFunc))))
			return E_FAIL;
	}

	if (!dsFile.empty())
	{
		if (FAILED(CreateDomainShader(dsFile, ToString(dsFunc))))
			return E_FAIL;
	}

	if (!gsFile.empty())
	{
		if (FAILED(CreateGeometryShader(gsFile,ToString(gsFunc))))
			return E_FAIL;
	}

	if (!psFile.empty())
	{
		if (FAILED(CreatePixelShader(psFile, ToString(psFunc))))
			return E_FAIL;
	}

	// Render State 복원
	m_Topology = topology;

	m_RSType = rsType;
	m_DSType = dsType;
	m_BSType = bsType;
	m_Domain = domain;


	return S_OK;
}

int CGraphicsShader::Save(const wstring& _strFilePath)
{
	//CShader::Save(_strFilePath);
	SetRelativePath(CPathMgr::GetRelativePath(_strFilePath));

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"wb");

	if (nullptr == pFile)
		return E_FAIL;

	// CShader 공통 데이터 Save
	if (FAILED(SaveShaderData(pFile)))
	{
		fclose(pFile);
		return E_FAIL;
	}

	// Graphics Shader 데이터
	SaveWString(ToWString(m_VSFileName), pFile);
	SaveWString(ToWString(m_VSFunc), pFile);

	SaveWString(ToWString(m_HSFileName), pFile);
	SaveWString(ToWString(m_HSFunc), pFile);

	SaveWString(ToWString(m_DSFileName), pFile);
	SaveWString(ToWString(m_DSFunc), pFile);

	SaveWString(ToWString(m_GSFileName), pFile);
	SaveWString(ToWString(m_GSFunc), pFile);

	SaveWString(ToWString(m_PSFileName), pFile);
	SaveWString(ToWString(m_PSFunc), pFile);


	fwrite(&m_Topology, sizeof(D3D11_PRIMITIVE_TOPOLOGY), 1, pFile);

	fwrite(&m_RSType, sizeof(RS_TYPE), 1, pFile);
	fwrite(&m_DSType, sizeof(DS_TYPE), 1, pFile);
	fwrite(&m_BSType, sizeof(BS_TYPE), 1, pFile);
	fwrite(&m_Domain, sizeof(SHADER_DOMAIN), 1, pFile);

	fclose(pFile);

	return S_OK;
}