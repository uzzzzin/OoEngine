#include "pch.h"
#include "CComputeShader.h"

#include "CPathMgr.h"
#include "CDevice.h"

CComputeShader::CComputeShader()
	:CShader(ASSET_TYPE::COMPUTE_SHADER)
{
}

CComputeShader::~CComputeShader()
{
}

int CComputeShader::CreateComputeShader(const wstring& _strFileName, const string& _strFuncName)
{
	wstring strContentPath = CPathMgr::GetContentPath();
	wstring strFullFilePath = strContentPath + L"shader\\" + _strFileName;
	
	if (FAILED(D3DCompileFromFile(strFullFilePath.c_str(), nullptr
		, D3D_COMPILE_STANDARD_FILE_INCLUDE
		, _strFuncName.c_str(), "cs_5_0", D3DCOMPILE_DEBUG, 0
		, m_CSBlob.GetAddressOf(), m_ErrBlob.GetAddressOf())))
	{
		if (nullptr != m_ErrBlob)
		{
			char* pErrMsg = (char*)m_ErrBlob->GetBufferPointer();
			MessageBoxA(nullptr, pErrMsg, "Compute Shader Compile Failed!!", MB_OK);
		}
		else
		{
			wstring msg = GetName() + L" : 파일을 찾을 수 없습니다.";
			MessageBox(nullptr, msg.c_str(), L"Compute Shader Compile Failed!!", MB_OK);
		}
		return E_FAIL;
	}

	DEVICE->CreateComputeShader(m_CSBlob->GetBufferPointer()
		, m_CSBlob->GetBufferSize(), nullptr
		, m_CS.GetAddressOf());

	return S_OK;
}

void CComputeShader::UpdateData()
{
}
