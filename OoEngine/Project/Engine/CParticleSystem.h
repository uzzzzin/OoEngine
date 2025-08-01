#pragma once
#include "CRenderComponent.h"

#include "CParticleUpdateShader.h";
class CStructuredBuffer;

struct tParticleSpawnCount
{
    int SpawnCount; // 틱당 파티클 생성 개수
    UINT padding[3];
};

class CParticleSystem :
    public CRenderComponent
{
private:
    Ptr<CParticleUpdateShader>  m_ParticleUpdateCS;
    CStructuredBuffer*          m_ParticleBuffer;
    CStructuredBuffer*          m_SpawnCountBuffer; // SpawnCount 전달 용도

    Ptr<CTexture>               m_ParticleTexture;

    UINT                        m_SpawnCount; // 틱당 파티클 생성 개수 Spawn Count Per tick
    float                       m_AccTime;  // 누적 시간

    // particle
    UINT                        m_ParticleCapacity; // 파티클 최대 개수(용량)
    UINT                        m_SpawnRate; // 초당 파티클 생성 개수 Spawn Per Second
public:
    void SetParticleTexture(Ptr<CTexture> _Texture) { m_ParticleTexture = _Texture; }

    void CalculateSpawnCount();

public:
    virtual void finaltick() override;
    virtual void render() override;
    virtual void UpdateData() override;

public:
    CParticleSystem();
    ~CParticleSystem();
};
