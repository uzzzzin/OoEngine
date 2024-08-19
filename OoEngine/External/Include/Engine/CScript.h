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
    virtual void finaltick() final {} // 자식 스크립트들은 finaltick을 안 쓸거예요

    void Destroy();

public:
    CScript();
    ~CScript();
};

