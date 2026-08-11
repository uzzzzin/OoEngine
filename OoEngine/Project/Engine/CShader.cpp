#include "pch.h"
#include "CShader.h"

CShader::CShader(ASSET_TYPE _Type)
	: CAsset(_Type, true)
{
}

CShader::~CShader()
{
}

void CShader::AddScalarParam(const wstring& _strDesc, SCALAR_PARAM _Param) 
{ 
	m_vecScalarParam.push_back(tShaderScalarParam{ _strDesc, _Param }); 

	// 벡터가 변경되었으니 저장
	wstring path = CPathMgr::GetContentPath();
	path += m_relativeShaderDataPath;

	this->Save(path);
}

void CShader::AddTexParam(const wstring& _strDesc, TEX_PARAM _Param)
{
	m_vecTexParam.push_back(tShaderTexParam{ _strDesc, _Param });

	// 벡터가 변경되었으니 저장
	wstring path = CPathMgr::GetContentPath();
	path += m_relativeShaderDataPath;

	this->Save(path);
}

void CShader::DeleteScalarParam(SCALAR_PARAM _Param)
{
	// 벡터를 카피한다.
	vector<tShaderScalarParam> copyVec = m_vecScalarParam;

	// 인자로 들어올 삭제할 Param을 찾아서 벡터에서 삭제한다.
	for (auto iter = copyVec.begin(); iter != copyVec.end();)
	{
		if (_Param != iter->Param)
		{
			++iter;
		}
		else
		{
			iter = copyVec.erase(iter);
			break;
		}
	}

	// 멤버로 들고 있던 벡터를 클리어함.
	VecScalarParamReset();

	// 인자로 들어온 Param을 삭제하고 기존의 Scalar Param 값들을
	// 다시 멤버로 들고 있는 벡터에 집어 넣는다
	for (int i = 0; i < copyVec.size(); ++i)
	{
		AddScalarParam(copyVec[i].strDesc, copyVec[i].Param);
	}


	// 벡터가 변경되었으니 저장
	wstring path = CPathMgr::GetContentPath();
	path += m_relativeShaderDataPath;

	this->Save(path);
}

void CShader::DeleteTexParam(TEX_PARAM _Param)
{
	// 벡터를 카피한다.
	vector<tShaderTexParam> copyVec = m_vecTexParam;

	// 인자로 들어올 삭제할 Param을 찾아서 벡터에서 삭제한다.
	for (auto iter = copyVec.begin(); iter != copyVec.end();)
	{
		if (_Param != iter->Param)
		{
			++iter;
		}
		else
		{
			iter = copyVec.erase(iter);
			break;
		}
	}

	// 멤버로 들고 있던 벡터를 클리어함.
	VecTexParamReset();

	// 인자로 들어온 Param을 삭제하고 기존의 Scalar Param 값들을
	// 다시 멤버로 들고 있는 벡터에 집어 넣는다
	for (int i = 0; i < copyVec.size(); ++i)
	{
		AddTexParam(copyVec[i].strDesc, copyVec[i].Param);
	}


	// 벡터가 변경되었으니 저장
	wstring path = CPathMgr::GetContentPath();
	path += m_relativeShaderDataPath;

	this->Save(path);
}

wstring CShader::FindScalarParamDesc(SCALAR_PARAM _paramType)
{
	for (int i = 0; i < m_vecScalarParam.size(); ++i)
	{
		if (_paramType != m_vecScalarParam[i].Param)
			continue;

		// 해당 Scalar Param이 있다면 Desc 반환
		return m_vecScalarParam[i].strDesc;
	}

	// Scalar Param Desc가 없어서 반환할 것이 없음.
	return L"";
}

wstring CShader::FindTexParamDesc(TEX_PARAM _paramType)
{
	for (int i = 0; i < m_vecTexParam.size(); ++i)
	{
		if (_paramType != m_vecTexParam[i].Param)
			continue;

		// 해당 Scalar Param이 있다면 Desc 반환
		return m_vecTexParam[i].strDesc;
	}

	// Scalar Param Desc가 없어서 반환할 것이 없음.
	return L"";
}

void CShader::SetRelativeShaderDataPath()
{
	// ShaderData 상대경로 설정
	wstring path = L"shaderData\\";
	path += GetKey();
	path += L".shaderdata";

	m_relativeShaderDataPath = path;
}

bool CShader::ChangeScalarParamDesc(SCALAR_PARAM _Param, const wstring& _newDesc)
{
	for (int i = 0; i < m_vecScalarParam.size(); ++i)
	{
		if (_Param != m_vecScalarParam[i].Param)
			continue;

		// 해당 Scalar Param이 있다면 변경.
		m_vecScalarParam[i].strDesc = _newDesc;

		wstring path = CPathMgr::GetContentPath();
		path += m_relativeShaderDataPath;

		this->Save(path);

		return true;
	}

	return false; // 해당 ScalarParam이 없어요. 실패.
}

bool CShader::ChangeTexParamDesc(TEX_PARAM _Param, const wstring& _newDesc)
{
	for (int i = 0; i < m_vecTexParam.size(); ++i)
	{
		if (_Param != m_vecTexParam[i].Param)
			continue;

		// 해당 Texture Param이 있다면 변경.
		m_vecTexParam[i].strDesc = _newDesc;

		// 벡터가 변경되었으니 Shader Save
		wstring path = CPathMgr::GetContentPath();
		path += m_relativeShaderDataPath;
		this->Save(path);

		return true;
	}

	return false; // 해당 ScalarParam이 없어요. 실패.
}

int CShader::LoadShaderData(FILE* _pFile)
{
	if (nullptr == _pFile)
		return E_FAIL;

	// 1. Scalar Param 개수 로드
	size_t scalarParamCount = 0;
	fread(&scalarParamCount, sizeof(size_t), 1, _pFile);
	m_vecScalarParam.resize(scalarParamCount);

	// 2. Scalar Param 로드, Scalar Description 로드
	//fread(m_vecScalarParam.data(), sizeof(tShaderScalarParam), m_vecScalarParam.size(), pFile);
	for (int i = 0; i < scalarParamCount; ++i)
	{
		LoadWString(m_vecScalarParam[i].strDesc, _pFile);
		fread(&m_vecScalarParam[i].Param, sizeof(UINT), 1, _pFile);
	}

	// 3. Tex Param 개수 로드
	size_t texParamCount = 0;
	fread(&texParamCount, sizeof(size_t), 1, _pFile);
	m_vecTexParam.resize(texParamCount);

	// 4. Tex Param Description, Tex Param 로드
	//fread(m_vecTexParam.data(), sizeof(tShaderScalarParam), m_vecTexParam.size(), pFile);
	for (int i = 0; i < texParamCount; ++i)
	{
		LoadWString(m_vecTexParam[i].strDesc, _pFile);
		fread(&m_vecTexParam[i].Param, sizeof(UINT), 1, _pFile);
	}
}

int CShader::SaveShaderData(FILE* _pFile)
{
	if (nullptr == _pFile)
		return E_FAIL;

	// 1. Scalar Param 개수 저장
	size_t paramCount = m_vecScalarParam.size();
	fwrite(&paramCount, sizeof(size_t), 1, _pFile);

	// 2. Scalar Description 저장, Scalar Param 저장
	//fwrite(m_vecScalarParam.data(), sizeof(tShaderScalarParam), m_vecScalarParam.size(), pFile);
	for (int i = 0; i < m_vecScalarParam.size(); ++i)
	{
		SaveWString(m_vecScalarParam[i].strDesc, _pFile);
		fwrite(&m_vecScalarParam[i].Param, sizeof(UINT), 1, _pFile);
	}

	// 3. Tex Param 개수 저장
	size_t paramCountTex = m_vecTexParam.size();
	fwrite(&paramCountTex, sizeof(size_t), 1, _pFile);

	// 4. Tex Param Description, Tex Param 저장
	//fwrite(m_vecTexParam.data(), sizeof(tShaderTexParam), m_vecTexParam.size(), pFile);
	for (int i = 0; i < m_vecTexParam.size(); ++i)
	{
		SaveWString(m_vecTexParam[i].strDesc, _pFile);
		fwrite(&m_vecTexParam[i].Param, sizeof(UINT), 1, _pFile);
	}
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

	int result = LoadShaderData(pFile);

	fclose(pFile);
	return result;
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

	int result = SaveShaderData(pFile);

	fclose(pFile);
	return result;
}