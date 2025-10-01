#pragma once
#include "CRenderComponent.h"
class CMeshRender :
    public CRenderComponent
{
public:
    virtual void UpdateData() override;
    virtual void finaltick() override;
    virtual void render() override;

public:
    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

public:
    CLONE(CMeshRender)
    CMeshRender();
    ~CMeshRender();
};

