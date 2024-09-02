#pragma once
#include "CComponent.h"

#include "CTimeMgr.h"
#include "CKeyMgr.h"

#include "CGameObject.h"
#include "components.h"

class CScript :
    public CComponent
{
private:
    UINT        m_iScriptType;

public:
    virtual void finaltick() final {} // 자식 Script들은 finaltick을 안 쓸 거예요.

    virtual void BeginOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {} // 자식 Script들도 충돌 관련 함수는 쓸 수 있도록 할 거예요.
    virtual void Overlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}
    virtual void EndOverlap(CCollider2D* _Collider, CGameObject* _OtherObj, CCollider2D* _OtherCollider) {}

public:
    CScript();
    ~CScript();
};

