#include "pch.h"
#include "CParticleUpdateShader.h"

#include "CStructuredBuffer.h"
#include "CAssetMgr.h"

CParticleUpdateShader::CParticleUpdateShader()
	: CComputeShader(32, 1, 1)
	, m_ParticleBuffer(nullptr)
	, m_SpawnCountBuffer(nullptr)
{
	//m_NoiseTexture = CAssetMgr::GetInst()->Load<CTexture>(L"noise\\noise_03.jpg",L"texture\\noise\\noise_03.jpg");
	m_NoiseTexture = CAssetMgr::GetInst()->Load<CTexture>(L"texture\\noise\\noise_04.png",L"texture\\noise\\noise_04.png");
}

CParticleUpdateShader::~CParticleUpdateShader()
{
}

int CParticleUpdateShader::UpdateData()
{
	if (nullptr == m_ParticleBuffer || nullptr == m_SpawnCountBuffer || nullptr == m_NoiseTexture)
	{
		return E_FAIL;
	}

	m_ParticleBuffer->UpdateData_CS_UAV(0);
	m_SpawnCountBuffer->UpdateData_CS_UAV(1);
	m_NoiseTexture->UpdateData_CS_SRV(20);
	m_ModuleBuffer->UpdateData_CS_SRV(21);

	m_ConstBuffer.iArr[0] = m_ParticleBuffer->GetElementCount(); // Particle Capacity 전달
	m_ConstBuffer.v4Arr[0] = Vec4(m_ParticleGOWorldPos.x, m_ParticleGOWorldPos.y, m_ParticleGOWorldPos.z, 1.f);
	return S_OK;
}

void CParticleUpdateShader::Clear()
{
	m_ParticleBuffer->Clear_UAV();
	m_ParticleBuffer = nullptr; // 다음 Particle System 컴포넌트의 구조화 버퍼 CS 계산해야 하기 때문

	m_SpawnCountBuffer->Clear_UAV();
	m_SpawnCountBuffer = nullptr;

	m_NoiseTexture->Clear_CS_SRV(20);

	m_ModuleBuffer->Clear_SRV();
	m_ModuleBuffer = nullptr;
}

void CParticleUpdateShader::CalculateGroupCount()
{
	m_GroupX = m_ParticleBuffer->GetElementCount() / m_ThreadsPerGroupX;
	m_ParticleBuffer->GetElementCount() % m_ThreadsPerGroupX ? m_GroupX += 1 : m_GroupX;

	m_GroupY = 1;
	m_GroupZ = 1;
}