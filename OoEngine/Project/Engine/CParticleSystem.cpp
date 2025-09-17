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
	, m_AccTime(0)
{
	// ParticleSystem Component가 사용할 Particle Update 용도의 Compute Shader 설정
	m_ParticleUpdateCS = (CParticleUpdateShader*)CAssetMgr::GetInst()->FindAsset<CComputeShader>(L"ParticleUpdateShader").Get();

	// ParticleSystem Component가 사용할 메시, 머터리얼 설정
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"PointMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"ParticleMtrl"));

	// 파티클 정보를 저장할 구조화 버퍼 생성
	m_ParticleBuffer = new CStructuredBuffer;
	m_ParticleBuffer->Create(sizeof(tParticle), m_ParticleCapacity, SB_TYPE::READ_WRITE, false); // gpu 상에서만 파티클 데이터 업뎃
	//m_ParticleBuffer->SetName(L"ParticleBuffer");

	// 파티클 Spawn Count를 저장할 구조화 버퍼 생성
	m_SpawnCountBuffer = new CStructuredBuffer;
	m_SpawnCountBuffer->Create(sizeof(tParticleSpawnCount),1, SB_TYPE::READ_WRITE, true);
	//m_SpawnCountBuffer->SetName(L"SpawnCountBuffer");

	//! Module 초기값 데이터 설정
	// Spawn Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::SPAWN] = true;
	m_Module.SpawnRate = 100;
	m_Module.SpawnColor = Vec4(1.f, 1.f, 1.f, 1.f);
	m_Module.MinLife = 1.f;
	m_Module.MaxLife = 3.f;
	m_Module.MinSpawnScale = Vec4(30.f, 5.f, 5.f, 1.f);
	m_Module.MaxSpawnScale = Vec4(40.f, 10.f, 15.f, 1.f);
	m_Module.SpawnRangeShape = 1;
	m_Module.SpawnRangeShapeScale = Vec3(100.f, 50.f, 50.f);
	m_Module.SpawnBlockRangeShapeScale = Vec3(0, 90.f, 90.f);
	m_Module.SpaceType = 1;

	// Spawn Burst Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::SPAWN_BURST] = false;
	m_Module.SpawnBurstRepeat = true;
	m_Module.SpawnBurstCount = 100;
	m_Module.SpawnBurstInterval = 2.f;

	// Add Velocity Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::ADD_VELOCITY] = true;
	m_Module.AddVelocityType = 1;
	m_Module.AddVelocityFixedDir = Vec3(1.f , 0.f, 0.f);
	m_Module.AddMinSpeed = 200;
	m_Module.AddMaxSpeed = 500;

	// Scale Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::SCALE] = false;
	m_Module.StartScale = 1.f;
	m_Module.EndScale = 5.f;

	// Drag Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::DRAG] = true;
	m_Module.EndNormalizedAge = 0.8f;
	m_Module.LimitSpeed = 10.f;

	// NoiseForce Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::NOISE_FORCE] = false;
	m_Module.NoiseForceInterval = 0.5f;
	m_Module.NoiseForcePower = 20.f;

	// Render Module
	m_Module.enabled[(UINT)PARTICLE_MODULE::RENDER] = true;
	m_Module.EndColor = Vec3(1.f, 0.f, 0.f);
	m_Module.AlphaFade = true;
	m_Module.AlphaFadeStartNormalizedAge = 0.7f;
	m_Module.VelocityAlignment = true;

	// Module 구조화 버퍼 생성
	m_ModuleBuffer = new CStructuredBuffer;
	m_ModuleBuffer->Create(sizeof(tParticleModule), 1, SB_TYPE::READ_WRITE, true, &m_Module);
}

CParticleSystem::CParticleSystem(const CParticleSystem& _Other)
	: CRenderComponent(_Other)
	, m_ParticleUpdateCS(_Other.m_ParticleUpdateCS)
	, m_ParticleBuffer(nullptr)
	, m_SpawnCountBuffer(nullptr)
	, m_ParticleTexture(_Other.m_ParticleTexture)
	, m_ParticleCapacity(_Other.m_ParticleCapacity)
	, m_AccTime(0.f)
	, m_Module(_Other.m_Module)
	, m_ModuleBuffer(nullptr)
	, m_BurstAccTime(0.f)
{
	assert(_Other.m_ParticleBuffer && _Other.m_SpawnCountBuffer && _Other.m_ModuleBuffer);

	m_ParticleBuffer = new CStructuredBuffer(*_Other.m_ParticleBuffer);
	m_SpawnCountBuffer = new CStructuredBuffer(*_Other.m_SpawnCountBuffer);
	m_ModuleBuffer = new CStructuredBuffer(*_Other.m_ModuleBuffer);
}

CParticleSystem::~CParticleSystem()
{
	delete m_ParticleBuffer;
	delete m_SpawnCountBuffer;
	delete m_ModuleBuffer;
}

void CParticleSystem::finaltick()
{
	// Spawn Rate에 따른 이번 틱에서 생성시킬 파티클의 수 구하기 -> GPU로 전달까지.
	CalculateSpawnCount();

	// Compute Shader
	m_ParticleUpdateCS->SetParticleGOWorldPos(Transform()->GetWorldPos());
	m_ParticleUpdateCS->SetModuleBuffer(m_ModuleBuffer);
	m_ParticleUpdateCS->SetParticleBuffer(m_ParticleBuffer);
	m_ParticleUpdateCS->SetSpawnCountBuffer(m_SpawnCountBuffer);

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
	m_ModuleBuffer->UpdateData(21);
	Transform()->UpdateData();

	GetMaterial()->SetTexParam(TEX_0, m_ParticleTexture);
	GetMaterial()->UpdateData();
	GetMesh()->render_particle(m_ParticleCapacity);

	m_ParticleBuffer->Clear_SRV();
	m_ModuleBuffer->Clear_SRV();
}

void CParticleSystem::UpdateData()
{
}

void CParticleSystem::SetParticleCapacity(UINT _Capacity)
{
	m_ParticleCapacity = _Capacity;

	if (m_ParticleBuffer->GetElementCount() < m_ParticleCapacity)
	{
		m_ParticleBuffer->Create(sizeof(tParticle), m_ParticleCapacity, SB_TYPE::READ_WRITE, false, nullptr);
	}
}

void CParticleSystem::CalculateSpawnCount()
{
	m_AccTime += DT;
	tParticleSpawnCount sc = { };

	if (true == m_Module.enabled[(UINT)PARTICLE_MODULE::SPAWN])
	{
		// Spawn Rate에 따른 이번 틱에서 생성시킬 파티클의 수 구하기 = 스폰 개수
		float spawnInterval = 1.f / (float)m_Module.SpawnRate; // 파티클 하나가 생성되기 까지 걸리는 시간 간격 
		// ex) 10개/초 → 0.1초마다 1개 생성
		UINT SpawnCount = 0; // <--- 스폰 개수

		if (m_AccTime > spawnInterval) // 다음 파티클의 스폰 간격
		{
			// 흘러간 시간이 파티클 하나의 텀보다 클 때, --> 파티클 스폰해야 할 때!
			// 생성해야 할 파티클의 개수를 계산 (누적 시간 안에 몇 개 생성 가능한지)
			float val = m_AccTime / spawnInterval;
			SpawnCount = (UINT)val;
			m_AccTime -= (float)SpawnCount * spawnInterval; // 생성한 파티클 개수만큼의 시간만큼 빼서, 다음 틱을 위한 잔여 시간만 남김
		}

		sc.SpawnCount = SpawnCount;
	}

	if (true == m_Module.enabled[(UINT)PARTICLE_MODULE::SPAWN_BURST])
	{
		UINT BurstCount = 0;
		if (0.f == m_BurstAccTime) // 맨 처음
		{
			BurstCount = m_Module.SpawnBurstCount;
		}

		m_BurstAccTime += DT;

		if (m_Module.SpawnBurstRepeat && m_BurstAccTime >= m_Module.SpawnBurstInterval) // Burst하고 흘러간 시간이 Burst주기보다 길 때 --> 파티클 Burst 또 진행!
		{
			m_BurstAccTime -= m_Module.SpawnBurstInterval; // 누적 BurstTime에서 Burst주기를 빼 잔여 시간만 남김.
			BurstCount += m_Module.SpawnBurstCount;
		}

		sc.SpawnCount += BurstCount; // 이번 프레임에서 BurstCount만큼 파티클 생성시키겠다는 뜻
	}

	// SpawnCount -> GPU로 전달
	m_SpawnCountBuffer->SetData(&sc);
}

void CParticleSystem::SaveToFile(FILE* _File)
{	
	// 0. Mesh, Mtrl 저장
	CRenderComponent::SaveToFile(_File);
	
	// 1. Particle Update Compute Shader 저장
	Ptr<CComputeShader> pParticleUpdateCS = m_ParticleUpdateCS.Get();
	SaveAssetRef(pParticleUpdateCS, _File);

	// 2. Particle Texture 저장
	SaveAssetRef(m_ParticleTexture, _File);

	// 3. Particle Capacity 저장
	fwrite(&m_ParticleCapacity, sizeof(UINT), 1, _File);

	// 4. Particle Module 저장
	fwrite(&m_Module, sizeof(tParticleModule), 1, _File);
}

void CParticleSystem::LoadFromFile(FILE* _File)
{
	// 0. Mesh, Mtrl 로드
	CRenderComponent::LoadFromFile(_File);

	// 1. Particle Update Compute Shader 로드
	// TODO Save Load 코드 다름
	//Ptr<CComputeShader> pParticleUpdateCS = m_ParticleUpdateCS.Get();
	//LoadAssetRef(pParticleUpdateCS, _File);
	//m_ParticleUpdateCS = (CParticleUpdateShader*)pParticleUpdateCS.Get();
	LoadAssetRef(m_ParticleUpdateCS, _File);

	// 2. Particle Texture 로드
	LoadAssetRef(m_ParticleTexture, _File);

	// 3. Particle Capacity 로드
	fread(&m_ParticleCapacity, sizeof(UINT), 1, _File);
	SetParticleCapacity(m_ParticleCapacity);

	// 4. Particle Module 로드
	fread(&m_Module, sizeof(tParticleModule), 1, _File);
}