#include "pch.h"
#include "CComputeShader.h"

#include "CPathMgr.h"
#include "CDevice.h"
#include "CConstBuffer.h"

CComputeShader::CComputeShader(UINT _ThreadPerGroupX, UINT _ThreadPerGroupY, UINT _ThreadPerGroupZ)
	: CShader(ASSET_TYPE::COMPUTE_SHADER)
	, m_GroupX(1)
	, m_GroupY(1)
	, m_GroupZ(1)
	, m_ThreadsPerGroupX(_ThreadPerGroupX)
	, m_ThreadsPerGroupY(_ThreadPerGroupY)
	, m_ThreadsPerGroupZ(_ThreadPerGroupZ)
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
			MessageBox(nullptr, msg.c_str(), L"Compute Shader file does not exist !!", MB_OK);
		}
		return E_FAIL;
	}

	DEVICE->CreateComputeShader(m_CSBlob->GetBufferPointer()
		, m_CSBlob->GetBufferSize(), nullptr
		, m_CS.GetAddressOf());

	return S_OK;
}

int CComputeShader::Execute()
{
	if(FAILED(UpdateData()))
	{
		return E_FAIL;
	}

	CalculateGroupCount();

	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::MATERIAL_CONST); // 상수 데이터 -> CS로
	pCB->SetData(&m_ConstBuffer);
	pCB->UpdateData_CS();

	// CS 실행
	CONTEXT->CSSetShader(m_CS.Get(), nullptr, 0);
	CONTEXT->Dispatch(m_GroupX, m_GroupY, m_GroupZ);

	Clear();

	return S_OK;
}
