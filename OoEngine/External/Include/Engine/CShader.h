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

public:
    virtual int UpdateData() = 0;

private:
    virtual int Load(const wstring& _strFilePath) = 0;
    virtual int Save(const wstring& _strFilePath) = 0;

    CLONE_DISABLE(CShader)
public:
    CShader(ASSET_TYPE _Type);
    ~CShader();
};

