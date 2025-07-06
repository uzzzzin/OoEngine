#include "pch.h"
#include "CParticleSystem.h"

#include "CStructuredBuffer.h"

CParticleSystem::CParticleSystem()
	: CRenderComponent(COMPONENT_TYPE::PARTICLESYSTEM)
	, m_ParticleBuffer(nullptr)
	, m_ParticleCapacity(10)
{
	m_ParticleBuffer = new CStructuredBuffer;
	m_ParticleBuffer->Create(sizeof(tParticle), m_ParticleCapacity, SB_TYPE::READ_WRITE, false, nullptr); // gpu 상에서만 파티클 데이터 업뎃
	m_ParticleBuffer->SetName(L"ParticleBuffer");
}

CParticleSystem::~CParticleSystem()
{
	delete m_ParticleBuffer;
}

void CParticleSystem::finaltick()
{
	m_ParticleBuffer->UpdateData_CS_UAV(0);
}

void CParticleSystem::render()
{
}

void CParticleSystem::UpdateData()
{
}