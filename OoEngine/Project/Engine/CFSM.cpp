#include "pch.h"
#include "CFSM.h"

#include "CTaskMgr.h"
#include "CStateMachine.h"

CFSM::CFSM(CFSM* _Origin, bool _bEngine)
	: CAsset(ASSET_TYPE::FSM, _bEngine)
	, m_Master(_Origin)
	, m_Blackboard(nullptr)
	, m_StateMachine(nullptr)
	, m_CurState(nullptr)
{
	// case: original FSM
	if (!m_Master)
		m_Blackboard = new CBlackboard();
	else
		m_Blackboard = _Origin->m_Blackboard;


}
CFSM::~CFSM()
{
	// case: original FSM
	if (!m_Master)
	{
		Delete_Map(m_mapState);
		if (m_Blackboard)
		{
			delete m_Blackboard;
		}
	}
}

void CFSM::finaltick()
{
	if (m_CurState)
	{
		// 현재 State의 FSM을 this로 지정하고 finaltick 돌림
		m_CurState->m_FSM = this;
		m_CurState->finaltick();
	}
}

void CFSM::AddState(const wstring& _StateName, CState* _State)
{
	assert(!(FindState(_StateName)));

	_State->m_FSM = this;
	m_mapState.insert(make_pair(_StateName, _State));
}

void CFSM::DeleteState(const wstring& _StateKey)
{
	CState* pState = FindState(_StateKey);

	if (pState == nullptr)
	{
		MessageBoxA(nullptr, "해당 키를 가진 스테이트가 없습니다.", "Delete State Failed", MB_OK);
		return;
	}

	delete pState;
	m_mapState.erase(_StateKey);
}

CState* CFSM::FindState(const wstring& _StateName)
{
	map<wstring, CState*>::iterator iter = m_mapState.find(_StateName);

	if (iter == m_mapState.end())
		return nullptr;

	return iter->second;
}

CFSM* CFSM::GetFSMIstance()
{
	CFSM* pFSMInst = new CFSM(this, true);

	pFSMInst->m_mapState = m_mapState;

	return pFSMInst;
}

void CFSM::ChangeState(const wstring& _strStateName)
{
	CState* pNextState = FindState(_strStateName);
	assert(pNextState);

	// 현재 스테이트와 같다면 리턴
	if (pNextState == m_CurState)
		return;

	// TaskMgr에 등록
	FTask pTask = {};
	pTask.Type = TASK_TYPE::CHANGE_STATE;
	pTask.Param_1 = (UINT_PTR)m_StateMachine->GetOwner();
	pTask.Param_2 = (UINT_PTR)pNextState;

	CTaskMgr::GetInst()->AddTask(pTask);
}

void CFSM::ChangeState_proc(CState* _pNextState)
{
	if (m_CurState)
		m_CurState->Exit();

	m_CurState = _pNextState;
	m_CurState->m_FSM = this;
	m_CurState->Enter();
}


int CFSM::Save(const wstring& _strRelativePath)
{
	//TODO 채우기
	return 0;
}

int CFSM::Load(const wstring& _strFilePath)
{
	//TODO 채우기
	return 0;
}