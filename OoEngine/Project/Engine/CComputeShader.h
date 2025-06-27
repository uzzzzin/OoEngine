#pragma once
#include "CShader.h"
class CComputeShader :
    public CShader
{
private:
    ComPtr<ID3D11ComputeShader>      m_CS;
    ComPtr<ID3DBlob>                 m_CSBlob;

public:
    int CreateComputeShader(const wstring& _strFileName, const string& _strFuncName);

public:
    virtual void UpdateData();
private:
    virtual int Load(const wstring& _strFilePath) { return E_FAIL; }
    virtual int Save(const wstring& _strFilePath) { return E_FAIL; }

public:
    CComputeShader();
    ~CComputeShader();
};

