#pragma once
#include "CComputeShader.h"

class CStructuredBuffer;

class CParticleUpdateShader :
    public CComputeShader
{
private:
    CStructuredBuffer* m_ParticleBuffer; // Particle Buffer
    CStructuredBuffer* m_SpawnCountBuffer; // 틱당 몇 개의 파티클이 스폰되는지

public:
    void SetParticleBuffer(CStructuredBuffer* _Buffer) { m_ParticleBuffer = _Buffer; } // Particle System 컴포넌트에서 세팅
    void SetSpawnCountBuffer(CStructuredBuffer* _Buffer) { m_SpawnCountBuffer = _Buffer; } // Particle System 컴포넌트에서 세팅
public:
    virtual int UpdateData() override;
    virtual void Clear() override;
    virtual void CalculateGroupCount() override;

public:
    CParticleUpdateShader();
    ~CParticleUpdateShader();
};

