#pragma once
#include "CAsset.h"

struct tShaderScalarParam
{
    string          strDesc;
    SCALAR_PARAM    Param;
};

struct tShaderTexParam
{
    string          strDesc;
    TEX_PARAM       Param;
};

class CShader :
    public CAsset
{
protected:
    ComPtr<ID3DBlob>            m_ErrBlob;

    vector<tShaderScalarParam>  m_vecScalarParam;
    vector<tShaderTexParam>     m_vecTexParam;

public:
    void AddScalarParam(const string& _strDesc, SCALAR_PARAM _Param) { m_vecScalarParam.push_back(tShaderScalarParam{_strDesc, _Param}); }
    void AddTexParam(const string& _strDesc, TEX_PARAM _Param) { m_vecTexParam.push_back(tShaderTexParam{_strDesc, _Param}); }

    const vector<tShaderScalarParam>& GetScalarParam() { return m_vecScalarParam; }
    const vector<tShaderTexParam>& GetTexParam() { return m_vecTexParam; }

    // 세팅 리셋
    void VecScalarParamReset() { m_vecScalarParam.clear(); }
    void VecTexParamReset() { m_vecTexParam.clear(); }

    bool ChangeScalarParamDesc(SCALAR_PARAM _Param, const string& _newDesc); // 인자로 들어온 ScalarParam의 Description을 변경하는 함수

public:
    virtual int UpdateData() = 0;

public:
    virtual int Load(const wstring& _strFilePath);
    virtual int Save(const wstring& _strFilePath);

    CLONE_DISABLE(CShader)
public:
    CShader(ASSET_TYPE _Type);
    ~CShader();
};

