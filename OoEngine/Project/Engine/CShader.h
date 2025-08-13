#pragma once
#include "CAsset.h"

class CShader :
    public CAsset
{
protected:
    ComPtr<ID3DBlob>    m_ErrBlob;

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

