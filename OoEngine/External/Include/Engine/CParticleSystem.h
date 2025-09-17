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

    // particle
    Ptr<CTexture>               m_ParticleTexture;
    UINT                        m_ParticleCapacity; // 파티클 최대 개수(용량)
    float                       m_AccTime;  // 누적 시간

    // Module
    tParticleModule             m_Module;
    CStructuredBuffer*          m_ModuleBuffer; // Module Data Buffer;
    float                       m_BurstAccTime; // Burst 누적 시간

public:
    void SetParticleTexture(Ptr<CTexture> _Texture) { m_ParticleTexture = _Texture; }
    void SetParticleCapacity(UINT _Capacity);
    void CalculateSpawnCount();

public:
    virtual void finaltick() override;
    virtual void render() override;
    virtual void UpdateData() override;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;
public:
    CLONE(CParticleSystem)
    CParticleSystem();
    CParticleSystem(const CParticleSystem& _Other);
    ~CParticleSystem();
};
