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
	// 어떤 방향으로 충돌했는지 판단하고 처리를 시작해줘야 함.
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
	if (nullptr == _OtherGO->Movement())
		return;

	// ================================================
	// 어디에 끼어있는 지 판단하고 땅붙, 벽붙을 유지할 수 있도록..
	//! 1. 필요한 값들 가져오기
	//! 2. 어떤 방향으로 충돌중인건지 감지 & 유지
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
	Vec3 vGOCurPos = _OtherGO->Transform()->GetCurWorldPos(); //GetWorldPos();
	Vec3 vGOScale = _OtherGO->Collider2D()->GetColliderFinalScale(); // 플레이어 크기
	Vec3 vGOVel = _OtherGO->Movement()->GetVelocity();     // 플레이어 속도

	//! 2. 충돌중인 방향 감지 & 유지
	// 2-1. 땅을 밟고 있는 상태 유지
	// 충돌 GO 발바닥 위치 구하기 (현재 위치)
	float fGOCurFootY = vGOCurPos.y - (vGOScale.y / 2.f);

	// [조건] 충돌 GO의 발바닥이 플랫폼(this) 윗면 근처(오차범위 안)에 있는가?
	// 플랫폼을 파고든 것 ~ 플랫폼에서 살짝 뜬 거 사이
	// (Platform Top - Permit Range) ~ (Platform Top + Permit Range)
	bool bNearPlatformTop = (fGOCurFootY >= fPlatformTop - m_fPermitRange) && (fGOCurFootY <= fPlatformTop + m_fPermitRange);

	// 중력 때문에 내려가는 힘이 있거나 정지 상태라면?
	// 속도가 0보다 큰 상태라면 -> 충돌체 GO가 계속 올라가고 있는 상태에 다른 플랫폼(this)랑 부딪힌 상태? 점프하는 걸 방해할 순 없지요..
	// 속도가 0보다 작은 상태라면 -> 플랫폼으로 착지하려는 상태 -> 착지
	// 속도가 0인 상태 -> 유지
	bool bFalling = vGOVel.y <= 0.f;

	if (true == bNearPlatformTop && true == bFalling)
	{
		// 지금 땅 위 충돌중 ㅇㅇ 내려가지마세요
		SnapToTop(_OtherGO, fPlatformTop, vGOScale.y);
		return;
	}

	if (0 != m_bSideCollision)
	{
		// 겹침 길이를 계산해서 가로 충돌인지, 세로 충돌인지 먼저 판별
		// (충돌체 반 폭 + 플랫폼 반 폭) - 둘 사이의 거리
		float fLenX = (vGOScale.x / 2.f + vPlatformScale.x / 2.f) - abs(vGOCurPos.x - vPlatformPos.x);
		float fLenY = (vGOScale.y / 2.f + vPlatformScale.y / 2.f) - abs(vGOCurPos.y - vPlatformPos.y);

		// 세로 겹침이 더 얇다 -> 위/아래 충돌!
		if (fLenY < fLenX)
		{
			// 머리 쿵 박는 중 (GO 상승중..)
			// 속도가 위로 향하고 있고,
			// GO가 플랫폼보다 확실히 아래에 있어야 함.
			if(vGOVel.y > 0.f && vGOCurPos.y < vPlatformPos.y)
				SnapToBottom(_OtherGO, fPlatformBottom, vGOScale.y);
			// 착지는 이미 위에서 처리함.
		}
		else
		{
			if (vGOCurPos.x < vPlatformPos.x)
			{
				// 벽 왼쪽에 있는 상태
				// GO가 오른쪽으로 파고들려고 할 때만 충돌 유지
				if(vGOVel.x >= 0.f)
					SnapToLeft(_OtherGO, fPlatformLeft, vGOScale.x);
			}
			else
			{
				// 벽 오른쪽에 있는 상태
				// GO가 왼쪽으로 파고들려고 할 때만 충돌 유지
				if(vGOVel.x <= 0)
					SnapToRight(_OtherGO, fPlatformRight, vGOScale.x);
			}
		}

		//// 2-2. 머리를 꿍 박은 상태 유지 
		//// [조건] 충돌 GO의 머리가 플랫폼(this) 아랫면 근처(오차범위 안)에 있는가?
		//// 플랫폼에서 살짝 떠서(공간이 생겼다는 뜻) 내려간 것 ~ 플랫폼을 파고들어 올라간 것
		//// (Platform Bottom - Permit Range) ~ (Platform Bottom + Permit Range)
		//float fGOCurHeadY = vGOCurPos.y + (vGOScale.y / 2.f);
		//bool bNearPlatformBottom = (fGOCurHeadY >= fPlatformBottom - m_fPermitRange) && (fGOCurHeadY <= fPlatformBottom + m_fPermitRange);

		//// 속도가 0보다 큰 상태 -> 충돌체 GO가 점프해서 의도적으로 머리 꿍한 것.
		//// 무시해야 할 것 : 속도가 0보다 작거나 같음 -> 그냥 지나가다가 혹은 떨어지다 스친 것.
		//bool bRising = vGOVel.y > 0.f;

		//if (true == bNearPlatformBottom && true == bRising)
		//{
		//	SnapToBottom(_OtherGO, fPlatformBottom, vGOScale.y);
		//	return;
		//}

		//// 2-3.옆 벽에 부딪힌 상태 유지
		//// ---> 위/아래 충돌중이 아니라면 옆 충돌.
		//// 충돌된 GO가 플랫폼보다 왼쪽에서 있다면 왼쪽 충돌 유지, 오른쪽에 있다면 오른쪽 충돌 유지
		//// 그러나 벽이랑 다른 방향으로 가려고 할 땐 충돌 유지를 하면 안 됨.
		//// == 충돌을 끝내고 벽에서 멀어진다는 것
		//if (vGOCurPos.x < vPlatformPos.x)
		//{
		//	// 벽 왼쪽에 있는 상태
		//	// GO가 오른쪽으로 파고들려고 할 때만 충돌 유지
		//	if(vGOVel.x >= 0.f)
		//		SnapToLeft(_OtherGO, fPlatformLeft, vGOScale.x);
		//}
		//else
		//{
		//	// 벽 오른쪽에 있는 상태
		//	// GO가 왼쪽으로 파고들려고 할 때만 충돌 유지
		//	if(vGOVel.x <= 0)
		//		SnapToRight(_OtherGO, fPlatformRight, vGOScale.x);
		//}
	}
}

void CPlatformScript::EndOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	if (nullptr == _OtherGO->Movement())
		return;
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
	//_ColGO->Movement()->SetGround(true);
	// 이번 프레임에도 땅을 밟고 있어요 Check 값 넘겨줌
	_ColGO->Movement()->SetGroundCheck(true);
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