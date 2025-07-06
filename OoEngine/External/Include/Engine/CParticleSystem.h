#pragma once
#include "CRenderComponent.h"

class CStructuredBuffer;

class CParticleSystem :
    public CRenderComponent
{
private:
    CStructuredBuffer* m_ParticleBuffer;

    UINT m_ParticleCapacity; // 파티클 최대 개수(용량)

public:
    virtual void finaltick() override;
    virtual void render() override;
    virtual void UpdateData() override;

public:
    CParticleSystem();
    ~CParticleSystem();
};

