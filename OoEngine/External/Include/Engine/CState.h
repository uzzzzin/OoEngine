#pragma once
#include "CEntity.h"

class CFSM;
class CStateMachine;

class CState :
    public CEntity
{
private:
    CFSM*       m_FSM;
    const UINT  m_StateType;

public:
    virtual void finaltick() = 0;
    virtual void Enter() = 0;
    virtual void Exit() = 0;

protected:
    void* GetBlackboardData(const wstring& _strKey);
    CFSM* GetFSM() { return m_FSM; }

    void ChangeState(const wstring& _strStateName);

public:
    UINT GetStateType() { return m_StateType; }

    //TODO 임시로 풀어놓은 것
    //TODO 나중에 다 막고 개별 State에서 무조건 구현하는 식으로
    virtual void SaveToFile(FILE* _File) {}
    virtual void LoadFromFile(FILE* _File) {}

public:
    CGameObject* GetOwnerObj();

    CLONE_DISABLE(CState);
public:

    CState(UINT StateType);
    ~CState();

    friend class CFSM;
};