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
	if (nullptr == _OtherGO->Movement())
		return;
	// ================================================
	//! 1. 필요한 값들 가져오기
	//! 2. 어떤 방향으로 충돌해온건지 감지하기
	// ================================================
	
	//! 1. 필요한 값들 가져오기
	// 1-1. 내 정보 가져오기
	// 상하좌우 좌표 미리 구해두기
	Vec3 vPlatformPos = GetOwner()->Collider2D()->GetColliderFinalPos();
	Vec3 vPlatformScale = GetOwner()->Collider2D()->GetColliderFinalScale();

	float fPlatformTop = vPlatformPos.y + vPlatformScale.y / 2.f;
	float fPlatformBottom = vPlatformPos.y - vPlatformScale.y / 2.f;
	float fPlatformLeft = vPlatformPos.x - vPlatformScale.x / 2.f;
	float fPlatformRight = vPlatformPos.x + vPlatformScale.x / 2.f;

	// 1-2. 충돌한 GO의 정보 가져오기
	Vec3 vGOPrevPos = _OtherGO->Transform()->GetPrevWorldPos();
	Vec3 vGOCurPos = _OtherGO->Transform()->GetCurWorldPos(); //GetWorldPos();
	Vec3 vGOScale = _OtherGO->Collider2D()->GetColliderFinalScale(); // 플레이어 크기
	Vec3 vGOVel = _OtherGO->Movement()->GetVelocity();     // 플레이어 속도

	//! 2. 어떤 방향으로 충돌해온건지 판단하기
	// 땅으로 착지했는지 -> 위에 꿍 박았는지, 좌우 부딪혔는지 순서로 충돌 감지
	// 2-1. 땅으로 착지했는지?

	// 충돌한 GO의 발바닥 위치 구하기 (이전 기준)
	float fGOPrevFootY = vGOPrevPos.y - (vGOScale.y / 2.f);

	// [조건 1] 이전에.. GO의 발바닥이 플랫폼 윗면(Top)보다 높았거나 같았어야 함.
	// (약간의 오차 m_fPermitRange 정도는 봐줌z)
	bool bWasAbove = fGOPrevFootY >= (fPlatformTop - m_fPermitRange);

	// [조건 2] 그리고 지금 '떨어지는 중'이어야 함 (속도가 음수)
	// (올라가다가 닿은 건 착지가 아니니까...)
	bool bFalling = vGOVel.y <= 0.f;

	// 두 조건이 다 맞음 -> 너 착지했군
	if (true == bWasAbove && true == bFalling)
	{
		// - 발바닥을 플랫폼 윗면에 딱 붙임 (Snap)
		// - Y축 속도를 0으로 죽임 (Movement 정지)
		SnapToTop(_OtherGO, fPlatformTop, vGOScale.y);
		return;
	}

	// 2-2. 땅으로 착지하지 않았을 때
	if (0 != m_bSideCollision)
	{
		// 충돌한 GO의 머리 위치 구하기 (이전 기준)
		float fGOPrevHeadY = vGOPrevPos.y + (vGOScale.y / 2.f);

		// [조건 1] 이전에 내 머리가 플랫폼 바닥보다 아래에 있었음.
		// (얘도 오차는 허용 ㅇㅇ)
		bool bWasBelow = fGOPrevHeadY <= (fPlatformBottom + m_fPermitRange);

		// [조건 2] 위로 솟구치는중? 예를 들면 점프
		//TODO 위로 안 솟구치는데 위에 닿는 경우가 혹시 있을까요?
		bool bRising = vGOVel.y > 0.f;

		if (true == bWasBelow && true == bRising)
		{
			// 머리 쿵 박은 상태입니다
			SnapToBottom(_OtherGO, fPlatformBottom, vGOScale.y);
			return;
		}

		// 2-3. 위, 아래 다 아닐 때 -> Left,Right Side 충돌
		// 충돌한 GO가 플랫폼 중심보다 왼쪽에 있음 -> 왼쪽 벽에 부딪힘.
		// 충돌한 GO가 플랫폼 중심보다 오른쪽에 있음 -> 오른쪽 벽에 부딪힘.
		if (vGOCurPos.x < vPlatformPos.x)
		{
			SnapToLeft(_OtherGO, fPlatformLeft, vGOScale.x);
		}
		else
		{
			SnapToRight(_OtherGO, fPlatformRight, vGOScale.x);
		}
	}

}

void CPlatformScript::Overlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{

}

void CPlatformScript::EndOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{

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
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().y;

	// 1. 위치 보정 (Snap)
	// 플랫폼 윗면 + 내 키 절반 - 오프셋
	vPos.y = _PlatformTop + (_GOHeight / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 2. 수직 속도 0 (땅에 착지)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.y = 0.f; // 누적될 중력을 0으로 막아버림 (Movement에도 있는 로직이긴 함)
	_ColGO->Movement()->SetVelocity(vVel);

	// 3. 땅 상태 ON
	_ColGO->Movement()->SetGround(true);
}

void CPlatformScript::SnapToBottom(CGameObject* _ColGO, float _PlatformBottom, float _GOHeight)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().y;

	// 플랫폼 아랫면 - 내 키 절반 - 오프셋
	vPos.y = _PlatformBottom - (_GOHeight / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 올라가던 속도 차단 (머리 쿵)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	if (vVel.y > 0.f) 
	{
		vVel.y = 0.f;
	}
	_ColGO->Movement()->SetVelocity(vVel);
}

void CPlatformScript::SnapToLeft(CGameObject* _ColGO, float _PlatformLeft, float _GOWidth)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().x;

	// 플랫폼 왼쪽면 - 내 너비 절반 - 오프셋
	vPos.x = _PlatformLeft - (_GOWidth / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 가로 속도 0 (벽 파고들기를 막아볼게요)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.x = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);
}

void CPlatformScript::SnapToRight(CGameObject* _ColGO, float _PlatformRight, float _GOWidth)
{
	Vec3 vPos = _ColGO->Transform()->GetRelativePos();
	float fOffset = _ColGO->Collider2D()->GetOffsetPos().x;

	// 플랫폼 오른쪽면 + 내 너비 절반 - 오프셋
	vPos.x = _PlatformRight + (_GOWidth / 2.f) - fOffset;
	_ColGO->Transform()->SetRelativePos(vPos);

	// 가로 속도 0 (벽 파고드는 거 막기)
	Vec3 vVel = _ColGO->Movement()->GetVelocity();
	vVel.x = 0.f;
	_ColGO->Movement()->SetVelocity(vVel);
}