#pragma once
#include "CComputeShader.h"

class CStructuredBuffer;
class CTexture;

// Particle Update CS는 
// Default Particle Update Compute Shader 임.
// 만약 Particle Update 를 다르게 만들어가고 싶다면 이 클래스를 상속해 구현.
class CParticleUpdateShader :
    public CComputeShader
{
private:
    CStructuredBuffer* m_ParticleBuffer; // Particle Buffer
    CStructuredBuffer* m_SpawnCountBuffer; // 틱당 몇 개의 파티클이 스폰되는지
    CStructuredBuffer* m_ModuleBuffer; //  Particle Module 구조화 버퍼

    Ptr<CTexture> m_NoiseTexture;
    Vec3          m_ParticleGOWorldPos; // 파티클 오브젝트 World Position

public:
    void SetParticleBuffer(CStructuredBuffer* _Buffer) { m_ParticleBuffer = _Buffer; } // Particle System 컴포넌트에서 세팅
    void SetSpawnCountBuffer(CStructuredBuffer* _Buffer) { m_SpawnCountBuffer = _Buffer; } // Particle System 컴포넌트에서 세팅
    void SetModuleBuffer(CStructuredBuffer* _Buffer) { m_ModuleBuffer = _Buffer; } // Particle System 컴포넌트에서 세팅
    void SetNoiseTexture(Ptr<CTexture> _tex) { m_NoiseTexture = _tex; };
    void SetParticleGOWorldPos(Vec3 _pos) { m_ParticleGOWorldPos = _pos; }
public:
    virtual int UpdateData() override;
    virtual void Clear() override;
    virtual void CalculateGroupCount() override;

public:
    CParticleUpdateShader();
    ~CParticleUpdateShader();
};