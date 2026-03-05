#include "pch.h"
#include "CTiredTireScript.h"


CTiredTireScript::CTiredTireScript()
	: CScript(SCRIPT_TYPE::TIREDTIRESCRIPT)
    , gravityAccelScale(0.4f)
    , yBaseVelocity(250.f)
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
}

void CTiredTireScript::BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
    if (1 == _OtherObj->GetLayerIdx()) // 충돌한 것이 플랫폼 일 때
    {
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
}

void CTiredTireScript::Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}

void CTiredTireScript::EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider)
{
}