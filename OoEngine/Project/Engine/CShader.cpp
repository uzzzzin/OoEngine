#include "pch.h"
#include "CShader.h"

CShader::CShader(ASSET_TYPE _Type)
	: CAsset(_Type, true)
{
}

CShader::~CShader()
{
}


void CShader::SetRelativeShaderDataPath()
{
	// ShaderData 상대경로 설정
	wstring path = L"shaderData\\";
	path += GetKey();
	path += L".shaderdata";

	m_relativeShaderDataPath = path;
}

bool CShader::ChangeScalarParamDesc(SCALAR_PARAM _Param, const string& _newDesc)
{
	for (int i = 0; i < m_vecScalarParam.size(); ++i)
	{
		if (_Param != m_vecScalarParam[i].Param)
			continue;

		// 해당 Scalar Param이 있다면 변경.
		m_vecScalarParam[i].strDesc = _newDesc;
		this->Save(CPathMgr::GetContentPath() + m_relativeShaderDataPath);
		return true;
	}

	return false; // 해당 ScalarParam이 없어요. 실패.
}

int CShader::Load(const wstring& _strFilePath)
{
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"rb");

	if (nullptr == pFile)
	{
		wstring msg = _strFilePath;
		msg += L"\n쉐이더 데이터 로드에 실패했습니다.";
		MessageBox(nullptr, msg.c_str(), L"Shader Data Save Failed", MB_OK);
		return E_FAIL;
	}

	// 1. Scalar Param 개수 로드
	size_t scalarParamCount = 0;
	fread(&scalarParamCount, sizeof(size_t), 1, pFile);
	m_vecScalarParam.resize(scalarParamCount);

	// 2. Scalar Param 로드, Scalar Description 로드
	fread(m_vecScalarParam.data(), sizeof(tShaderScalarParam), m_vecScalarParam.size(), pFile);

	// 3. Tex Param 개수 로드
	size_t texParamCount = 0;
	fread(&texParamCount, sizeof(size_t), 1, pFile);
	m_vecTexParam.resize(texParamCount);

	// 4. Tex Param Description, Tex Param 로드
	fread(m_vecTexParam.data(), sizeof(tShaderScalarParam), m_vecTexParam.size(), pFile);

	fclose(pFile);
	return S_OK;
}

int CShader::Save(const wstring& _strFilePath)
{
	SetRelativePath(CPathMgr::GetRelativePath(_strFilePath));

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, _strFilePath.c_str(), L"wb");

	if (nullptr == pFile)
	{
		//MessageBox(nullptr, L"쉐이더 데이터 저장에 실패했습니다.", L"Shader Data Save Failed", MB_OK);
		return E_FAIL;
	}

	// 1. Scalar Param 개수 저장
	size_t paramCount = m_vecScalarParam.size();
	fwrite(&paramCount, sizeof(size_t), 1, pFile);
	
	// 2. Scalar Param 저장, Scalar Description 저장
	fwrite(m_vecScalarParam.data(), sizeof(tShaderScalarParam), m_vecScalarParam.size(), pFile);

	// 3. Tex Param 개수 저장
	size_t paramCountTex = m_vecTexParam.size();
	fwrite(&paramCountTex, sizeof(size_t), 1, pFile);

	// 4. Tex Param Description, Tex Param 저장
	fwrite(m_vecTexParam.data(), sizeof(tShaderTexParam), m_vecTexParam.size(), pFile);

	fclose(pFile);
	return S_OK;
}