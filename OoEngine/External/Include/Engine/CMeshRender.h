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
    CLONE(CMeshRender)
    CMeshRender();
    ~CMeshRender();
};

