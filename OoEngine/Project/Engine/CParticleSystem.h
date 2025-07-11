#pragma once
#include "CRenderComponent.h"

#include "CParticleUpdateShader.h";
class CStructuredBuffer;

class CParticleSystem :
    public CRenderComponent
{
private:
    Ptr<CParticleUpdateShader>  m_ParticleUpdateCS;
    CStructuredBuffer*          m_ParticleBuffer;

    UINT                        m_ParticleCapacity; // 파티클 최대 개수(용량)

    Ptr<CTexture>               m_ParticleTexture;

public:
    void SetParticleTexture(Ptr<CTexture> _Texture) { m_ParticleTexture = _Texture; }

public:
    virtual void finaltick() override;
    virtual void render() override;
    virtual void UpdateData() override;

public:
    CParticleSystem();
    ~CParticleSystem();
};
