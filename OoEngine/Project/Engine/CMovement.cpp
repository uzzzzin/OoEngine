#include "pch.h"
#include "CMovement.h"

#include "CTimeMgr.h"
#include "CTransform.h"

CMovement::CMovement()
	: CComponent(COMPONENT_TYPE::MOVEMENT)
	, m_fMass(1.f)
	, m_vGravityDir(Vec3(0.f, -1.f, 0.f))
	, m_vGravityAccel(981.f)
	, m_fInitSpeed(0.f)
	, m_fMaxSpeed_Ground(100.f)
	, m_fMaxSpeed_InAir(1000.f)
	, m_fFrictionScale(1000.f)
	, m_bUseGravity(true)
	, m_bGround(false)
	, m_MoveDir(0)
	, m_bGroundCheck(false)
{
}

CMovement::CMovement(const CMovement& _Origin)
	: CComponent(_Origin)
	, m_vGravityDir(_Origin.m_vGravityDir)
	, m_vGravityAccel(_Origin.m_vGravityAccel)
	, m_fMass(_Origin.m_fMass)
	, m_fInitSpeed(_Origin.m_fInitSpeed)
	, m_fMaxSpeed_Ground(_Origin.m_fMaxSpeed_Ground)
	, m_fMaxSpeed_InAir(_Origin.m_fMaxSpeed_InAir)
	, m_bUseGravity(_Origin.m_bUseGravity)
	, m_bGround(false)
	, m_MoveDir(0)
	, m_bGroundCheck(false)
{
}

CMovement::~CMovement()
{
}

void CMovement::begin()
{
}

void CMovement::finaltick()
{
	// 이번 프레임도 땅을 밟고 있는 판정인지 아닌지 값 넘겨줌
	m_bGround = m_bGroundCheck;
	m_bGroundCheck = false; // 체크값 리셋

	// ------------------------------
	//! 0. 가속도 계산
	// ------------------------------
	float invMass0 = (m_fMass > 0.f) ? 1.f / m_fMass : 0.f; // 분모 0되는 거 방지
	m_vAccel = m_vForce * invMass0;

	// 중력을 사용
	if (true == m_bUseGravity)
	{
		if (false == m_bGround) // 땅 위가 아님. (공중)
		{
			m_vAccel += (m_vGravityDir * m_vGravityAccel);
		}
		else // 땅 위임.
		{
			if (m_vVelocity.y < 0.f)
				m_vVelocity.y = 0.f;
		}
	}

	// ------------------------------
	//! 1. 속도 계산
	// ------------------------------
	m_vVelocity += m_vAccel * DT; // 가속도를 속도에 반영

	// 최대 속도 제한
	float speed = m_vVelocity.Length();

	if (true == m_bGround) // 땅 위임.
	{
		if (speed > 0.f && speed > m_fMaxSpeed_Ground)
		{
			 m_vVelocity *= (m_fMaxSpeed_Ground / speed);
		}
	}
	else // 땅 위가 아님. (공중)
	{
		if (speed > 0.f && speed > m_fMaxSpeed_InAir)
		{
			m_vVelocity *= (m_fMaxSpeed_InAir / speed);
		}
	}

	// ------------------------------
	//! 2. 마찰력 계산 (X축)
	// ------------------------------
	// 물체에 적용되고 있는 힘이 없고,
	// 땅 위에 있는 상태,
	// x축 속도가 0이 아닌 경우
	// --> 마찰력을 적용 (외부에서 들어온 힘이 없지만, 아직 땅 위에서 미끄러지고 있는 상태)
	if (Vec3(0.f) == m_vForce && true == m_bGround && 0.f != m_vVelocity.x )
	{
		// 마찰력 크기
		float fFriction = -m_vVelocity.x / fabs(m_vVelocity.x);
		fFriction *= m_fFrictionScale; // 얼마나 빨리 멈출 지.

		// 순간 마찰력의 크기를 구해 가속도로 변환
		float invMass1 = (m_fMass > 0.f) ? 1.f / m_fMass : 0.f; // 분모 0되는 거 방지
		float fFrictionAccel = (fFriction * invMass1) * DT;

		// 속도가 감속보다 작으면 0으로. (-> 속도를 줄이다 멈추기 위함.)
		if (fabs(fFrictionAccel) > fabs(m_vVelocity.x)) 
		{
			m_vVelocity.x = 0.f;
		}
		else
		{
			m_vVelocity.x += fFrictionAccel;
		}
	}

	// ---------------------------------
	//! 3. 위치 계산 & x축 수평 스냅 적용
	// ---------------------------------
	if (true == m_bGround && Vec3(0.f) == m_vForce)
	{
		if (0.001f > fabs(m_vVelocity.x))
			m_vVelocity.x = 0.f;
	}
	Vec3 vGOPos = GetOwner()->Transform()->GetRelativePos();
	vGOPos += m_vVelocity * DT;
	GetOwner()->Transform()->SetRelativePos(vGOPos);

	// ------------------------------
	//! 4. 힘 리셋
	// ------------------------------
	// - 이동하고자 하는 매 순간 힘을 가하는 방식
	m_vForce = Vec3(0.f);
}

void CMovement::UpdateMoveDir()
{
	m_MoveDir = 0.f;

	Vec3 PrevPos = Transform()->GetPrevWorldPos();
	Vec3 CurPos = Transform()->GetCurWorldPos();

	Vec3 curDir = CurPos - PrevPos;

	if (curDir.x > 0)
	{
		m_MoveDir |= MOVE_RIGHT;
	}

	if (curDir.x < 0)
	{
		m_MoveDir |= MOVE_LEFT;
	}

	if (curDir.y > 0)
	{
		m_MoveDir |= MOVE_UP;
	}

	if (curDir.y < 0)
	{
		m_MoveDir |= MOVE_DOWN;
	}
}

void CMovement::SaveToFile(FILE* _File)
{
	fwrite(&m_fMass, sizeof(float), 1, _File);

	fwrite(&m_fInitSpeed, sizeof(float), 1, _File);
	fwrite(&m_fMaxSpeed_InAir, sizeof(float), 1, _File);
	fwrite(&m_fMaxSpeed_Ground, sizeof(float), 1, _File);
	fwrite(&m_fFrictionScale, sizeof(float), 1, _File);

	fwrite(&m_bUseGravity, sizeof(bool), 1, _File);
	fwrite(&m_bGround, sizeof(bool), 1, _File);

	fwrite(&m_vGravityAccel, sizeof(float), 1, _File);
}

void CMovement::LoadFromFile(FILE* _File)
{
	fread(&m_fMass, sizeof(float), 1, _File);

	fread(&m_fInitSpeed, sizeof(float), 1, _File);
	fread(&m_fMaxSpeed_InAir, sizeof(float), 1, _File);
	fread(&m_fMaxSpeed_Ground, sizeof(float), 1, _File);
	fread(&m_fFrictionScale, sizeof(float), 1, _File);

	fread(&m_bUseGravity, sizeof(bool), 1, _File);
	fread(&m_bGround, sizeof(bool), 1, _File);

	fread(&m_vGravityAccel, sizeof(float), 1, _File);
}
