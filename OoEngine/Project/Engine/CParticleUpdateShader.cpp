#include "pch.h"
#include "CParticleUpdateShader.h"

#include "CStructuredBuffer.h"

CParticleUpdateShader::CParticleUpdateShader()
	: CComputeShader(32, 1, 1)
	, m_ParticleBuffer(nullptr)
	, m_SpawnCountBuffer(nullptr)
{
}

CParticleUpdateShader::~CParticleUpdateShader()
{
}

int CParticleUpdateShader::UpdateData()
{
	if (nullptr == m_ParticleBuffer)
	{
		return E_FAIL;
	}

	m_ParticleBuffer->UpdateData_CS_UAV(0);
	m_SpawnCountBuffer->UpdateData_CS_UAV(1);
	m_ConstBuffer.iArr[0] = m_ParticleBuffer->GetElementCount(); // Particle Capacity 전달

	return S_OK;
}

void CParticleUpdateShader::Clear()
{
	m_ParticleBuffer->Clear_UAV();
	m_ParticleBuffer = nullptr; // 다음 Particle System 컴포넌트의 구조화 버퍼 CS 계산해야 하기 때문

	m_SpawnCountBuffer->Clear_UAV();
	m_SpawnCountBuffer = nullptr;
}

void CParticleUpdateShader::CalculateGroupCount()
{
	m_GroupX = m_ParticleBuffer->GetElementCount() / m_ThreadsPerGroupX;
	m_ParticleBuffer->GetElementCount() % m_ThreadsPerGroupX ? m_GroupX += 1 : m_GroupX;

	m_GroupY = 1;
	m_GroupZ = 1;
}