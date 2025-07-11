#include "pch.h"
#include "CParticleSystem.h"

#include "CDevice.h"
#include "CStructuredBuffer.h"
#include "CAssetMgr.h"
#include "CRenderMgr.h"
#include "components.h"

CParticleSystem::CParticleSystem()
	: CRenderComponent(COMPONENT_TYPE::PARTICLESYSTEM)
	, m_ParticleBuffer(nullptr)
	, m_ParticleCapacity(100)
{
	// ParticleSystem Component가 사용할 Particle Update 용도의 Compute Shader 설정
	m_ParticleUpdateCS = (CParticleUpdateShader*)CAssetMgr::GetInst()->FindAsset<CComputeShader>(L"ParticleUpdateShader").Get();

	// ParticleSystem Component가 사용할 메시, 머터리얼 설정
	SetMesh(CAssetMgr::GetInst()->FindAsset<CMesh>(L"PointMesh"));
	SetMaterial(CAssetMgr::GetInst()->FindAsset<CMaterial>(L"ParticleMtrl"));

	//! ParticleSystem Test - 파티클 10개의 정보를 구조화 버퍼에 강제 세팅
	Vec2 vResolution = CDevice::GetInst()->GetRenderResolution();
	float fTerm = vResolution.x / (m_ParticleCapacity + 1);

	tParticle arrPtcle[100] = {};

	for (int i = 0; i < m_ParticleCapacity; ++i)
	{
		arrPtcle[i].vWorldPos = Vec3((i + 1) * fTerm - (vResolution.x / 2.f), 0, 500);
		arrPtcle[i].vWorldScale = Vec3(5.f, 5.f, 5.f);
		arrPtcle[i].Active = true;
		arrPtcle[i].vColor = Vec3(1.f, 1.f, 0.f);
	}

	// 파티클 정보를 저장할 구조화 버퍼 생성
	m_ParticleBuffer = new CStructuredBuffer;
	m_ParticleBuffer->Create(sizeof(tParticle), m_ParticleCapacity, SB_TYPE::READ_WRITE, false, &arrPtcle); // gpu 상에서만 파티클 데이터 업뎃
	m_ParticleBuffer->SetName(L"ParticleBuffer");
}

CParticleSystem::~CParticleSystem()
{
	delete m_ParticleBuffer;
}

void CParticleSystem::finaltick()
{
	// Compute Shader
	m_ParticleUpdateCS->SetParticleBuffer(m_ParticleBuffer);

	if (FAILED(m_ParticleUpdateCS->Execute()))
	{
		assert(nullptr);
	}

	if (CRenderMgr::GetInst()->IsDebugOption()) // 디버그 모드 활성화 상태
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