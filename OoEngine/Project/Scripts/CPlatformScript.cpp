#include "pch.h"
#include "CPlatformScript.h"
#include "CHaikuScript.h"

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
	// LayerIdx : 2 Haiku
	// 하이쿠만 충돌 관련 로직을 진행할 거예요
	if (2 != _OtherGO->GetLayerIdx())
		return;

	// Platform 
	Vec3 MyColPos = _MyCol->GetColliderFinalPos();
	Vec3 MyColScale = _MyCol->GetColliderFinalScale();
	Vec2 PlatformLT = Vec2(MyColPos.x - MyColScale.x / 2.f, MyColPos.y + MyColScale.y / 2.f);
	Vec2 PlatformRB = Vec2(MyColPos.x + MyColScale.x / 2.f, MyColPos.y - MyColScale.y / 2.f);

	// GO
	Vec3 GOColPos = _OtherCol->GetColliderFinalPos();
	Vec3 GOColScale = _OtherCol->GetColliderFinalScale();

	// GO가 접촉한 방향 구하기
	_OtherGO->Movement()->UpdateMoveDir();
	MovementDir GODir = _OtherGO->Movement()->GetMoveDir();

	// GO Col의 이전 위치를 가지고 있는다.
	Vec3 GOPrevColPos = _OtherCol->GetColliderPrevFinalPos();

	// 위에서 아래로 충돌
	if ((GODir & MOVE_DOWN) && PlatformLT.y < GOPrevColPos.y - GOColScale.y / 2.f)
	{
		// 위로 위치 보정하는 함수로
		SnapToTop(_OtherGO, PlatformLT.y, GOColScale.y);
		_OtherCol->SetLastColDir(LAST_COL_DIR::UP);
	}
	// 아래서 위로 충돌
	else if ((GODir & MOVE_UP) && PlatformRB.y >= GOPrevColPos.y + GOColScale.y / 2.f)
	{
		// 아래로 위치 보정하는 함수로
		SnapToBottom(_OtherGO, PlatformRB.y, GOColScale.y);
		_OtherCol->SetLastColDir(LAST_COL_DIR::DOWN);
	}
	else
	{
		// 허용 범위 안에서 플랫폼을 넘어갈 때
		if ((PlatformLT.y - m_fPermitRange < GOPrevColPos.y - GOColScale.y / 2.f) && (PlatformLT.y + m_fPermitRange > GOPrevColPos.y - GOColScale.y / 2.f))
		{
			SnapToTop(_OtherGO, PlatformLT.y, GOColScale.y);
			_OtherCol->SetLastColDir(LAST_COL_DIR::UP);
		}
		// 좌우아래도 충돌 감지를 진행할 때
		else if(true == m_bSideCollision)
		{
			// Left 충돌
			if ((GODir & MOVE_RIGHT) && PlatformLT.x >= GOPrevColPos.x + GOColScale.x / 2.f)
			{
				SnapToLeft(_OtherGO, PlatformLT.x, GOColScale.x);
				_OtherCol->SetLastColDir(LAST_COL_DIR::LEFT);
			}
			// Right 충돌
			else if ((GODir & MOVE_LEFT) && PlatformRB.x <= GOPrevColPos.x - GOColScale.x / 2.f)
			{
				SnapToRight(_OtherGO, PlatformRB.x, GOColScale.x);
				_OtherCol->SetLastColDir(LAST_COL_DIR::RIGHT);
			}
		}
	}
}

void CPlatformScript::Overlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	// LayerIdx : 2 Haiku
	// 하이쿠만 충돌 관련 로직을 진행할 거예요
	if (2 != _OtherGO->GetLayerIdx())
		return;

	// Platform 
	Vec3 MyColPos = _MyCol->GetColliderFinalPos();
	Vec3 MyColScale = _MyCol->GetColliderFinalScale();
	Vec2 PlatformLT = Vec2(MyColPos.x - MyColScale.x / 2.f, MyColPos.y + MyColScale.y / 2.f);
	Vec2 PlatformRB = Vec2(MyColPos.x + MyColScale.x / 2.f, MyColPos.y - MyColScale.y / 2.f);

	// GO
	Vec3 GOColPos = _OtherCol->GetColliderFinalPos();
	Vec3 GOColScale = _OtherCol->GetColliderFinalScale();

	// GO가 접촉한 방향 구하기
	_OtherGO->Movement()->UpdateMoveDir();
	MovementDir GODir = _OtherGO->Movement()->GetMoveDir();

	// GO Col의 이전 위치를 가지고 있는다.
	Vec3 GOPrevColPos = _OtherCol->GetColliderPrevFinalPos();

	// 아래서 위로 충돌
	if ((GODir & MOVE_UP) && PlatformRB.y >= GOPrevColPos.y + GOColScale.y / 2.f)
	{
		// 아래로 위치 보정하는 함수로
		SnapToBottom(_OtherGO, PlatformRB.y, GOColScale.y);
		_OtherCol->SetLastColDir(LAST_COL_DIR::DOWN);
	}

	if (true == m_bSideCollision)
	{
		// Left 충돌
		if ((GODir & MOVE_RIGHT) && PlatformLT.x >= GOPrevColPos.x + GOColScale.x / 2.f)
		{
			SnapToLeft(_OtherGO, PlatformLT.x, GOColScale.x);
			_OtherCol->SetLastColDir(LAST_COL_DIR::LEFT);
		}
		// Right 충돌
		else if ((GODir & MOVE_LEFT) && PlatformRB.x <= GOPrevColPos.x - GOColScale.x / 2.f)
		{
			SnapToRight(_OtherGO, PlatformRB.x, GOColScale.x);
			_OtherCol->SetLastColDir(LAST_COL_DIR::RIGHT);
		}
	}
}

void CPlatformScript::EndOverlap(CCollider2D* _MyCol, CGameObject* _OtherGO, CCollider2D* _OtherCol)
{
	// LayerIdx : 2 Haiku
	// 하이쿠만 충돌 관련 로직을 진행할 거예요
	if (2 != _OtherGO->GetLayerIdx())
		return;

	CHaikuScript* HaikuScript = _OtherGO->GetScript<CHaikuScript>();

	HaikuScript->SubOverlapGround(GetOwner());

	// 더 이상 밟고 있는 땅이 없다면
	// GO는 땅 밟는 중이 아니에요
	if (HaikuScript->GetOverlapGroundCount() <= 0)
	{
		_OtherGO->Movement()->SetGround(false);
	}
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
	// 위로 올려줘야 함
	float newY = _PlatformTop + _GOHeight / 2.f;
	newY -= _ColGO->Collider2D()->GetOffsetPos().y;

	Vec3 GONewPos = _ColGO->Transform()->GetRelativePos();
	GONewPos.y = newY;
	// 플랫폼의 끝으로 Y를 올려줌
	_ColGO->Transform()->SetRelativePos(GONewPos);

	CHaikuScript* UnitScript = _ColGO->GetScript<CHaikuScript>();
	UnitScript->AddOverlapGround(GetOwner());

	if (UnitScript->GetOverlapGroundCount() > 0)
	{
		_ColGO->Movement()->SetGround(true);
	}
}
void CPlatformScript::SnapToBottom(CGameObject* _ColGO, float _PlatformBottom, float _GOHeight)
{
	// 천장 꿍
	// 아래로 밀어내줘야 함
	float newY = _PlatformBottom - _GOHeight / 2.f;
	newY -= _ColGO->Collider2D()->GetOffsetPos().y;

	Vec3 GONewPos = _ColGO->Transform()->GetRelativePos();
	GONewPos.y = newY;

	_ColGO->Transform()->SetRelativePos(GONewPos);
}
void CPlatformScript::SnapToLeft(CGameObject* _ColGO, float _PlatformLeft, float _GOWidth)
{
	// 오른쪽 벽 꿍
	// 왼쪽으로 밀어줘요오
	float newX = _PlatformLeft - _GOWidth / 2.f;
	newX -= _ColGO->Collider2D()->GetOffsetPos().x;

	Vec3 GONewPos = _ColGO->Transform()->GetRelativePos();
	GONewPos.x = newX;

	_ColGO->Transform()->SetRelativePos(GONewPos);
}
void CPlatformScript::SnapToRight(CGameObject* _ColGO, float _PlatformRight, float _GOWidth)
{
	// 왼쪽 벽 꿍
	// 오른쪽으로 밀어줍시다
	float newX = _PlatformRight + _GOWidth / 2.f;
	newX -= _ColGO->Collider2D()->GetOffsetPos().x;

	Vec3 GONewPos = _ColGO->Transform()->GetRelativePos();
	GONewPos.x = newX;

	_ColGO->Transform()->SetRelativePos(GONewPos);
}