#pragma once
#include "CComputeShader.h"
#include "CTexture.h"

class CSetColorShader :
    public CComputeShader
{
private:
    Ptr<CTexture> targetTexture;
    Vec4          clearColor;

public:
    void SetTargetTexture(Ptr<CTexture> _Texture) { targetTexture = _Texture; }
    void SetClearColor(Vec4 _color) { clearColor = _color; }

public:
    virtual int UpdateData() override;
    virtual void Clear() override;
    virtual void CalculateGroupCount() override;

public:
    CSetColorShader();
    ~CSetColorShader();
};

