#include "pch.h"
#include "CPlatformScript.h"

CPlatformScript::CPlatformScript()
	: CScript(SCRIPT_TYPE::PLATFORMSCRIPT)
	, m_bSideCollision(0) // 기본값: 구름 발판 (위만 밟힘)
	, m_fPermitRange(5.f)
{
	// 에디터 노출
	AddScriptProperty(PROPERTY_TYPE::INT, "Side Collision", &m_bSideCollision);
	AddScriptProperty(PROPERTY_TYPE::FLOAT, "Permit Range", &m_fPermitRange);
}

CPlatformScript::~CPlatformScript()
{
}

void CPlatformScript::begin()
{
}

void CPlatformScript::tick()
{
}

void CPlatformScript::BeginOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	//! 0. 충돌한 GO에 Movement Component가 없다면 충돌은 무시
	if (nullptr == _OtherGO->Movement())
		return;

	//! 1. 위치 및 크기 계산 (헬퍼 함수 사용으로 오류 방지)
	Vec3 vPlatformScale = Collider2D()->GetFinalScale();
	Vec3 vPlatformPos = Collider2D()->GetFinalPos();

	Vec3 vGOScale = _OtherGO->Collider2D()->GetFinalScale();
	Vec3 vGOPos = _OtherGO->Collider2D()->GetFinalPos();

	// 내 상하좌우 경계선 (World 기준)
	float vPlatformTopLine = vPlatformPos.y + vPlatformScale.y / 2.f;
	float vPlatformBottomLine = vPlatformPos.y - vPlatformScale.y / 2.f;
	float vPlatformLeftLine = vPlatformPos.x - vPlatformScale.x / 2.f;
	float vPlatformRightLine = vPlatformPos.x + vPlatformScale.x / 2.f;

	//! 2. 상대방의 "이전 프레임 위치" 가져오기 (진입 방향 판별용)
	Vec3 vPrevPos = _OtherGO->Transform()->GetPrevWorldPos();

	//! 3. 충돌 방향 판단 로직 (Classic Platformer Logic)
	// (1) 위에서 아래로 밟았나? (Land)
	// 조건 A: 이전 프레임의 발바닥이 내 윗면보다 높거나 비슷했어야 함 (PermitRange 관용 적용)
	bool bWasAbove = (vPrevPos.y - vGOScale.y / 2.f) >= (vPlatformTopLine - m_fPermitRange);

	// 조건 B: 현재 떨어지는 중이어야 함 (속도가 위로 솟구치는 중이면 뚫고 가야 함..)
	bool bFalling = _OtherGO->Movement()->GetVelocity().y <= 0.f;

	if (true == bWasAbove && true == bFalling)
	{
		SnapToTop(_OtherGO, vPlatformTopLine, vGOScale.y);
		return; // 착지했으면 다른 충돌은 볼 필요 없음
	}

	// (2) 옆이나 아래 충돌은 'Side Collision' 옵션이 켜져 있을 때만 처리
	if (1 == m_bSideCollision)
	{
		// (2-1) 아래에서 위로 박았나? (Head Bump)
		// 조건: 이전 머리가 내 아랫면보다 낮았어야 함
		bool bWasBelow = (vPrevPos.y + vGOScale.y / 2.f) <= (vPlatformBottomLine + m_fPermitRange);
		bool bRising = _OtherGO->Movement()->GetVelocity().y > 0.f;

		if (true == bWasBelow && true == bRising)
		{
			SnapToBottom(_OtherGO, vPlatformBottomLine, vGOScale.y);
			return;
		}

		// (2-2) 벽의 왼쪽에 박았나? (플레이어는 오른쪽으로 이동 중)
		// 조건: 이전 플레이어 오른쪽 끝이 내 왼쪽 벽보다 왼쪽에 있었어야 함
		if ((vPrevPos.x + vGOScale.x / 2.f) <= (vPlatformLeftLine + m_fPermitRange))
		{
			SnapToLeft(_OtherGO, vPlatformLeftLine, vGOScale.x);
		}
		// (2-3) 벽의 오른쪽에 박았나? (플레이어는 왼쪽으로 이동 중)
		// 조건: 이전 플레이어 왼쪽 끝이 내 오른쪽 벽보다 오른쪽에 있었어야 함
		else if ((vPrevPos.x - vGOScale.x / 2.f) >= (vPlatformRightLine - m_fPermitRange))
		{
			SnapToRight(_OtherGO, vPlatformRightLine, vGOScale.x);
		}
	}
}

void CPlatformScript::Overlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	//! 0. 충돌한 GO에 Movement Component가 없다면 충돌은 무시
	if (nullptr == _OtherGO->Movement())
		return;

	// 플레이어가 이미 나를 밟고 서 있는 상태라면 (Ground 상태)
	// 미세한 떨림 방지를 위해 계속 SnapToTop을 걸어줌
	if (true == _OtherGO->Movement()->IsGround())
	{
		// 내 윗면 위치 다시 계산
		Vec3 vPlatformScale = Collider2D()->GetFinalScale();
		Vec3 vPlatformPos = Collider2D()->GetFinalPos();
		float vPlatformTopLine = vPlatformPos.y + vPlatformScale.y / 2.f;

		// 상대방 키 가져오기 (여기서는 간략히 Transform Scale 대신 Collider Scale 사용)
		Vec3 vGOScale = _OtherGO->Collider2D()->GetFinalScale();
		Vec3 vGOPos = _OtherGO->Collider2D()->GetFinalPos();

		// 현재 플레이어 발바닥 높이
		float vGOBottomLine = _OtherGO->Transform()->GetRelativePos().y - (vGOScale.y / 2.f); // + _OtherCol->GetOffsetPos().y;

		// 오차 범위 내에 있으면 강제 고정 (파고들기 방지)
		if (abs(vGOBottomLine - vPlatformTopLine) < 5.f)
		{
			SnapToTop(_OtherGO, vPlatformTopLine, vGOScale.y);
		}
	}
}

void CPlatformScript::EndOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	//! 0. 충돌한 GO에 Movement Component가 없다면 충돌은 무시
	if (nullptr == _OtherGO->Movement()) 
		return;

	// 플랫폼을 벗어나면 땅이 아님 -> 중력 다시 적용됨
	_OtherGO->Movement()->SetGround(false);
}

void CPlatformScript::SaveToFile(FILE* _File)
{
	fwrite(&m_bSideCollision, sizeof(bool), 1, _File);
	fwrite(&m_fPermitRange, sizeof(float), 1, _File);
}

void CPlatformScript::LoadFromFile(FILE* _File)
{
	fread(&m_bSideCollision, sizeof(bool), 1, _File);
	fread(&m_fPermitRange, sizeof(float), 1, _File);
}

void CPlatformScript::SnapToTop(CGameObject* _ColGO, float _PlatformTop, float _GOHeight)
{
	// 1. 위치 보정 (Snap)
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().y;

	// 공식: 플랫폼 윗면 + 내 키 절반 - 오프셋
	vPos.y = _PlatformTop + (_GOHeight / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 2. 수직 속도 0 (착지)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.y = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);

	// 3. 땅 상태 ON
	_ColGO->Movement()->SetGround(true);
}

void CPlatformScript::SnapToBottom(CGameObject* _ColGO, float _PlatformBottom, float _GOHeight)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().y;

	// 공식: 플랫폼 아랫면 - 내 키 절반 - 오프셋
	vPos.y = _PlatformBottom - (_GOHeight / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 올라가던 속도 차단 (머리 쿵)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	if (vVel.y > 0.f) vVel.y = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);
}

void CPlatformScript::SnapToLeft(CGameObject* _ColGO, float _PlatformLeft, float _GOWidth)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().x;

	// 공식: 플랫폼 왼쪽면 - 내 너비 절반 - 오프셋
	vPos.x = _PlatformLeft - (_GOWidth / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 가로 속도 0 (벽 막힘)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.x = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);
}

void CPlatformScript::SnapToRight(CGameObject* _ColGO, float _PlatformRight, float _GOWidth)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().x;

	// 공식: 플랫폼 오른쪽면 + 내 너비 절반 - 오프셋
	vPos.x = _PlatformRight + (_GOWidth / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 가로 속도 0 (벽 막힘)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.x = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);
}