#include "pch.h"
#include "CNuttyScript.h"

CNuttyScript::CNuttyScript()
	: CScript(SCRIPT_TYPE::NUTTYSCRIPT)
	, m_spawnPos()
	, m_moveBoundaryX(100)
	, m_moveDir(2)
	, m_patrolRange(Vec2(50, 100))
	, m_bDetectCool(false)
	, m_detectCooldown(1.f)
	, m_detectCoolAccTime(0.f)
	, m_curHP(1)
	, m_maxHP(1)
{
	// 에디터 노출
	AddScriptProperty(PROPERTY_TYPE::FLOAT, "Move Boundary X", &m_moveBoundaryX);
	AddScriptProperty(PROPERTY_TYPE::VEC2, "Patrol Range", &m_patrolRange);
}

CNuttyScript::~CNuttyScript()
{
}

void CNuttyScript::begin()
{
	m_spawnPos = Transform()->GetRelativePos(); // 에디터 상에서 세팅된 위치를 Nutty의 스폰 위치로 저장
	StateMachine()->GetDynamicFSM()->ChangeState(L"Patrol");
}

void CNuttyScript::tick()
{
	GetRenderComponent()->GetDynamicMaterial()->SetScalarParam(SCALAR_PARAM::INT_3, m_moveDir);

	if (true == m_bDetectCool)
	{
		m_detectCoolAccTime += DT;

		if (m_detectCooldown < m_detectCoolAccTime)
			m_bDetectCool = false;
	}

}

void CNuttyScript::SaveToFile(FILE* _File)
{
	//! 일단 막아둡니다.... 
	/*fwrite(&m_moveBoundaryX, sizeof(float), 1, _File);
	fwrite(&m_patrolRange, sizeof(float), 1, _File);*/
}

void CNuttyScript::LoadFromFile(FILE* _File)
{
	/*fread(&m_moveBoundaryX, sizeof(float), 1, _File);
	fread(&m_patrolRange, sizeof(float), 1, _File);*/
}

void CNuttyScript::BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)\
{
	// 충돌한 게 플랫폼 레이어였을 때..
	// 부딪힌 방향을 알아내서 마지막 충돌 방향으로 업데이트 진행
	// 그게 좌우 충돌이었다? Nutty의 이동방향을 바꿔줌 (moveDir)
	if (1 == _OtherObj->GetLayerIdx()) // 충돌한 게 (1) 플랫폼이었을 때
	{
		// Platform
		Vec3 PlatformColPos = _OtherCollider->GetColliderFinalPos();
		Vec3 PlatformColScale = _OtherCollider->GetColliderFinalScale();
		Vec2 PlatformLT = Vec2(PlatformColPos.x - PlatformColScale.x / 2.f, PlatformColPos.y + PlatformColScale.y / 2.f);
		Vec2 PlatformRB = Vec2(PlatformColPos.x + PlatformColScale.x / 2.f, PlatformColPos.y - PlatformColScale.y / 2.f);

		// Nutty
		Vec3 NuttyColPos = _Collider->GetColliderFinalPos();
		Vec3 NuttyColScale = _Collider->GetColliderFinalScale();

		// Nutty와 Platform이 접촉한 방향을 구한다. (Nutty가 움직인 방향으로..)
		Movement()->UpdateMoveDir();
		MovementDir NuttyDir = Movement()->GetMoveDir();

		// Nutty의 이전 위치를 가지고 있는다.
		Vec3 NuttyPrevColPos = _Collider->GetColliderPrevFinalPos();

		// 위에서 아래로 충돌
		if ((NuttyDir & MOVE_DOWN) && PlatformLT.y < NuttyPrevColPos.y - NuttyColScale.y / 2.f)
		{
			_Collider->SetLastColDir(LAST_COL_DIR::UP);
		}
		// 아래서 위로 충돌
		else if ((NuttyDir & MOVE_UP) && PlatformRB.y >= NuttyPrevColPos.y + NuttyColScale.y / 2.f)
		{
			_Collider->SetLastColDir(LAST_COL_DIR::DOWN);
		}
		else
		{
			// Left 충돌
			if ((NuttyDir & MOVE_RIGHT) && PlatformLT.x >= NuttyPrevColPos.x + NuttyColScale.x / 2.f)
			{
				_Collider->SetLastColDir(LAST_COL_DIR::LEFT);
			}
			// Right 충돌
			else if ((NuttyDir & MOVE_LEFT) && PlatformRB.x <= NuttyPrevColPos.x - NuttyColScale.x / 2.f)
			{
				_Collider->SetLastColDir(LAST_COL_DIR::RIGHT);
			}
		}

		// 플랫폼의 좌우와 충돌했을 때는 좌우 방향 변경
		if (LAST_COL_DIR::LEFT == Collider2D()->GetLastColDir() || LAST_COL_DIR::RIGHT == Collider2D()->GetLastColDir())
		{
			ChangeMoveDir();
		}
	}

	// 충돌한 게 (4) 하이쿠의 검이었을 때 데미지 받다가 주거용
	if (4 == _OtherObj->GetLayerIdx())
	{
		TakeDamage();
	}
}

void CNuttyScript::TakeDamage()
{
	m_curHP -= 1;

	if (0 == m_curHP) // 죽음
	{
		StateMachine()->GetDynamicFSM()->ChangeState(L"Die");
	}
}