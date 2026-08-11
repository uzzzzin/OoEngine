#pragma once
#include "CAsset.h"

struct tShaderScalarParam
{
    wstring          strDesc;
    SCALAR_PARAM    Param;
};

struct tShaderTexParam
{
    wstring          strDesc;
    TEX_PARAM       Param;
};

class CShader :
    public CAsset
{
protected:
    ComPtr<ID3DBlob>            m_ErrBlob;

    vector<tShaderScalarParam>  m_vecScalarParam;
    vector<tShaderTexParam>     m_vecTexParam;

    wstring                     m_relativeShaderDataPath; // shaderData의 상대 경로

private:
    // 세팅 리셋
    void VecScalarParamReset() { m_vecScalarParam.clear(); }
    void VecTexParamReset() { m_vecTexParam.clear(); }

public:
    void AddScalarParam(const wstring& _strDesc, SCALAR_PARAM _Param);
    void AddTexParam(const wstring& _strDesc, TEX_PARAM _Param);

    void DeleteScalarParam(SCALAR_PARAM _Param);
    void DeleteTexParam(TEX_PARAM _Param);
    
    const vector<tShaderScalarParam>& GetScalarParam() { return m_vecScalarParam; }
    const vector<tShaderTexParam>& GetTexParam() { return m_vecTexParam; }

    // 타입을 넣으면 디스크립션이 있는 지 확인하고 있으면 반환하는 함수
    wstring FindScalarParamDesc(SCALAR_PARAM _paramType);
    wstring FindTexParamDesc(TEX_PARAM _paramType);

    // 알아서 키값으로 shaderData 상대경로 지정
    void SetRelativeShaderDataPath();
    wstring GetRelativeShaderDataPath() { return m_relativeShaderDataPath; }

    bool ChangeScalarParamDesc(SCALAR_PARAM _Param, const wstring& _newDesc); // 인자로 들어온 ScalarParam의 Description을 변경하는 함수
    bool ChangeTexParamDesc(TEX_PARAM _Param, const wstring& _newDesc); // 인자로 들어온 TexParam의 Description을 변경하는 함수

public:
    virtual int UpdateData() = 0;

protected:
    // 파일 Open/Close는 여기서 진행하지 않고,
    // Shader 공통 데이터를 쓰고 읽기만 함
    int SaveShaderData(FILE* _pFile);
    int LoadShaderData(FILE* _pFile);

public:
    virtual int Load(const wstring& _strFilePath);
    virtual int Save(const wstring& _strFilePath);

    CLONE_DISABLE(CShader)
public:
    CShader(ASSET_TYPE _Type);
    ~CShader();
};

