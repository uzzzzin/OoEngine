#include "pch.h"
#include "CParticleSystem.h"

#include "CDevice.h"
#include "CStructuredBuffer.h"
#include "CAssetMgr.h"
#include "CRenderMgr.h"
#include "CTimeMgr.h"
#include "components.h"

CParticleSystem::CParticleSystem()
	: CRenderComponent(COMPONENT_TYPE::PARTICLESYSTEM)
	, m_ParticleBuffer(nullptr)
	, m_ParticleCapacity(1000)
	, m_SpawnRate(30)
	, m_AccTime(0)
{
	// ParticleSystem Component가 사용할 Particle Update 용도의 Compute Shader 설정
	m_ParticleUpdateCS = (CParticleUpdateShader*)CAssetMgr::GetInst()->FindAsset<CComputeShader>(L"ParticleUpdateShader").Get();

	// ParticleSystem Component가 사용할 메시, 머터리얼 설정
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"PointMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"ParticleMtrl"));

	//! ParticleSystem Test - 파티클 10개의 정보를 구조화 버퍼에 강제 세팅
	Vec2 vResolution = CDevice::GetInst()->GetRenderResolution();
	float fTerm = vResolution.x / (m_ParticleCapacity + 1);

	tParticle arrPtcle[1000] = {};

	for (int i = 0; i < m_ParticleCapacity; ++i)
	{
		arrPtcle[i].vWorldPos = Vec3((i + 1) * fTerm - (vResolution.x / 2.f), 0, 500);
		arrPtcle[i].vWorldScale = Vec3(5.f, 5.f, 5.f);
		arrPtcle[i].Active = false;
		arrPtcle[i].vColor = Vec3(1.f, 1.f, 0.f);
	}

	// 파티클 정보를 저장할 구조화 버퍼 생성
	m_ParticleBuffer = new CStructuredBuffer;
	m_ParticleBuffer->Create(sizeof(tParticle), m_ParticleCapacity, SB_TYPE::READ_WRITE, false, &arrPtcle); // gpu 상에서만 파티클 데이터 업뎃
	//m_ParticleBuffer->SetName(L"ParticleBuffer");

	// 파티클 Spawn Count를 저장할 구조화 버퍼 생성
	m_SpawnCountBuffer = new CStructuredBuffer;
	m_SpawnCountBuffer->Create(sizeof(tParticleSpawnCount),1, SB_TYPE::READ_WRITE, true);
	//m_SpawnCountBuffer->SetName(L"SpawnCountBuffer");
}

CParticleSystem::~CParticleSystem()
{
	delete m_ParticleBuffer;
	delete m_SpawnCountBuffer;
}

void CParticleSystem::finaltick()
{
	// Spawn Rate에 따른 이번 틱에서 생성시킬 파티클의 수 구하기
	CalculateSpawnCount();

	// SpawnCount -> GPU로 전달
	tParticleSpawnCount sc = { m_SpawnCount, };
	m_SpawnCountBuffer->SetData(&sc);

	// Compute Shader
	m_ParticleUpdateCS->SetParticleBuffer(m_ParticleBuffer);
	m_ParticleUpdateCS->SetSpawnCountBuffer(m_SpawnCountBuffer);
	m_ParticleUpdateCS->SetParticleGOWorldPos(Transform()->GetWorldPos());

	if (FAILED(m_ParticleUpdateCS->Execute()))
	{
		assert(nullptr);
	}

	// DebugMode 활성화
	if (CRenderMgr::GetInst()->IsDebugOption())
	{
		GamePlayStatic::DrawDebugCross(Transform()->GetWorldPos(), 20.f, Vec3(1.f, 0.f, 1.f), true);
		//GamePlayStatic::DrawDebugCircle(Transform()->GetWorldPos(), 100, Vec3(1,0,1), true);
	}
}

void CParticleSystem::render()
{
	m_ParticleBuffer->UpdateData(17);
	Transform()->UpdateData();

	GetMaterial()->SetTexParam(TEX_0, m_ParticleTexture);
	GetMaterial()->UpdateData();
	GetMesh()->render_particle(m_ParticleCapacity);

	m_ParticleBuffer->Clear_SRV();
}

void CParticleSystem::UpdateData()
{
}

void CParticleSystem::CalculateSpawnCount()
{
	// Spawn Rate에 따른 이번 틱에서 생성시킬 파티클의 수 구하기
	float spawnInterval = 1.f / (float)m_SpawnRate; // 파티클 하나가 생성되기 까지 걸리는 시간 간격 
	// ex) 10개/초 → 0.1초마다 1개 생성
	m_AccTime += DT;
	m_SpawnCount = 0;

	if (spawnInterval < m_AccTime) // 다음 파티클의 스폰 간격
	{
		// 흘러간 시간이 파티클 하나의 텀보다 클 때,
		// 생성해야 할 파티클의 개수를 계산 (누적 시간 안에 몇 개 생성 가능한지)
		float val = m_AccTime / spawnInterval;
		m_SpawnCount = (UINT)val;
		m_AccTime -= (float)m_SpawnCount * spawnInterval; // 생성한 파티클 개수만큼의 시간만큼 빼서, 다음 틱을 위한 잔여 시간만 남김
	}

	//if (1.f < m_AccTime) // Test Code
	//{
	//	m_SpawnCount = 5;
	//	m_AccTime = 0.f;
	//}
}