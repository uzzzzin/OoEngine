#pragma once
#include "CComputeShader.h"
class CSetColorShader :
    public CComputeShader
{
public:
    virtual void UpdateData() override;
    virtual void Clear() override;

public:
    CSetColorShader();
    ~CSetColorShader();
};

