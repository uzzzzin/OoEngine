#include "pch.h"
#include "CTiredTireScript.h"


CTiredTireScript::CTiredTireScript()
	: CScript(SCRIPT_TYPE::TIREDTIRESCRIPT)
    , gravityAccelScale(0.4f)
    , yBaseVelocity(250.f)
    , m_curHP(3)
    , m_maxHP(3)
{
    AddScriptProperty(PROPERTY_TYPE::FLOAT, "gravityAccelScale", &gravityAccelScale);
}

CTiredTireScript::~CTiredTireScript()
{
}

void CTiredTireScript::begin()
{
	StateMachine()->GetDynamicFSM()->ChangeState(L"Idle");

    Collider2D()->SetLastColDir(LAST_COL_DIR::UP); // 무조건 첫 충돌은 플랫폼이라 UP으로 고정

    // 원본값을 들고 있음
    originGravityAccel = Movement()->GetGravityAccel();

    // 튀는 속도의 조절을 위해 원하는 scale값을 적용
    float pCurGravityAccel = originGravityAccel * gravityAccelScale;
    Movement()->SetGravityAccel(pCurGravityAccel);

}

void CTiredTireScript::tick()
{
    Vec3 vCurVel = Movement()->GetVelocity();
    if (0 != vCurVel.x)
    {
        vCurVel.x *= 0.9999;

        if (fabs(vCurVel.x) < 0.5f)
            vCurVel.x = 0;

        Movement()->SetVelocity(vCurVel);
    }
}

void CTiredTireScript::BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
    // 충돌한 것이 (1)플랫폼일 때
    if (1 == _OtherObj->GetLayerIdx())
    {
        // ======================================
        // 플랫폼의 어떤 부분과 충돌한 건지 알아내기
        // ======================================
        
        // Platform
        Vec3 PlatformColPos = _OtherCollider->GetColliderFinalPos();
        Vec3 PlatformColScale = _OtherCollider->GetColliderFinalScale();
        Vec2 PlatformLT = Vec2(PlatformColPos.x - PlatformColScale.x / 2.f, PlatformColPos.y + PlatformColScale.y / 2.f);
        Vec2 PlatformRB = Vec2(PlatformColPos.x + PlatformColScale.x / 2.f, PlatformColPos.y - PlatformColScale.y / 2.f);
    
        // TiredTire
        Vec3 TireColPos = _Collider->GetColliderFinalPos();
        Vec3 TireColScale = _Collider->GetColliderFinalScale();

        // TiredTire와 Platform이 접촉한 방향을 구한다. (TiredTire이 움직인 방향으로..)
        Movement()->UpdateMoveDir();
        MovementDir TireDir = Movement()->GetMoveDir();
    
        // TiredTire의 이전 위치를 가지고 있는다.
        Vec3 TirePrevColPos = _Collider->GetColliderPrevFinalPos();

        // 위에서 아래로 충돌
        if ((TireDir & MOVE_DOWN) && PlatformLT.y < TirePrevColPos.y - TireColScale.y / 2.f)
        {
            _Collider->SetLastColDir(LAST_COL_DIR::UP);
        }
        // 아래서 위로 충돌
        else if ((TireDir & MOVE_UP) && PlatformRB.y >= TirePrevColPos.y + TireColScale.y / 2.f)
        {
            _Collider->SetLastColDir(LAST_COL_DIR::DOWN);
        }
        else
        {
            // Left 충돌
            if ((TireDir & MOVE_RIGHT) && PlatformLT.x >= TirePrevColPos.x + TireColScale.x / 2.f)
            {
                _Collider->SetLastColDir(LAST_COL_DIR::LEFT);
            }
            // Right 충돌
            else if ((TireDir & MOVE_LEFT) && PlatformRB.x <= TirePrevColPos.x - TireColScale.x / 2.f)
            {
                _Collider->SetLastColDir(LAST_COL_DIR::RIGHT);
            }
        }

        // ================================================
        // 플랫폼 충돌 방향과 반대 방향으로 타이어가 튀도록 함
        // ================================================

        // 플랫폼의 위아래 충돌 시, y축 방향 변경으로 통통 튀는 느낌을 줌
        if (LAST_COL_DIR::UP == Collider2D()->GetLastColDir() || LAST_COL_DIR::DOWN == Collider2D()->GetLastColDir())
        {
            float bounceVelocity = fabsf(yBaseVelocity) * sqrtf(gravityAccelScale);

            Vec3 vVel = Movement()->GetVelocity();
            vVel.y = (vVel.y >= 0.f) ? -bounceVelocity : bounceVelocity; // 방향만 반대로, 크기는 고정

            Movement()->SetVelocity(vVel);

            // 높이 = 시작 속도의 제곱 / 중력 가속도
            // (높이는 속도의 제곱에 비례한다.)
            // 튀는 속도를 조절 -> 중력 가속도를 조절하면 됨.
            // 그러나 중력 가속도를 조절하면 높이가 높아짐. -> 속도도 줄여줘야 함
            // 중력 가속도의 조절한 배율의 제곱근을 구해서 적용시켜주면 됨!
        }

        // 플랫폼의 좌우 충돌 시, x축 방향 변경으로 통통 튀는 느낌을 줌
        if (LAST_COL_DIR::LEFT == Collider2D()->GetLastColDir() || LAST_COL_DIR::RIGHT == Collider2D()->GetLastColDir())
        {
            Vec3 v3 = Vec3(Movement()->GetVelocity().x * -1, Movement()->GetVelocity().y, Movement()->GetVelocity().z);
            Movement()->SetVelocity(v3);
        }
    }

    // =============================================================
    // 검과 부딪히면 체력을 깎음, 검의 공격과 반대 방향으로 타이어 밀어냄
    // =============================================================
    
    // 충돌한 것이 (4)하이쿠의 검일 때
    if (4 == _OtherObj->GetLayerIdx())
    {
        // HP를 깎아요
        TakeDamage();

        // 검이 왼쪽에서 쳤을 때 -> 타이어를 오른쪽으로 밀어내요
        if (_OtherCollider->GetColliderFinalPos().x < _Collider->GetColliderFinalPos().x)
        {
            Movement()->SetVelocity(Vec3(100, 0, 0));
        }
        // 검이 오른쪽에서 쳤을 때 -> 타이어를 왼쪽으로 밀어내요
        else
        {
            Movement()->SetVelocity(Vec3(-100, 0, 0));
        }
    }
}

void CTiredTireScript::Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CTiredTireScript::EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{

}

void CTiredTireScript::TakeDamage()
{
    m_curHP -= 1;

    if (0 == m_curHP) // 죽음
    {
        StateMachine()->GetDynamicFSM()->ChangeState(L"Die");
    }
}