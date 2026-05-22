#include "pch.h"
#include "CStateMgr.h"

#include "CHaikuAttackEndState.h"
#include "CHaikuDashState.h"
#include "CHaikuIdleAttackState.h"
#include "CHaikuIdleState.h"
#include "CHaikuJumpFallIdleAttackState.h"
#include "CHaikuJumpFallState.h"
#include "CHaikuJumpRiseDownAttackState.h"
#include "CHaikuJumpRiseIdleAttackState.h"
#include "CHaikuJumpRiseState.h"
#include "CHaikuJumpRiseUpAttackState.h"
#include "CHaikuWalkState.h"
#include "CNuttyDetectState.h"
#include "CNuttyDieState.h"
#include "CNuttyPatrolState.h"
#include "CNuttyTraceState.h"
#include "CTestNextState.h"
#include "CTestState.h"
#include "CTiredTireDieState.h"
#include "CTiredTireIdleState.h"

void CStateMgr::GetStateInfo(vector<wstring>& _vec)
{
	_vec.push_back(L"CHaikuAttackEndState");
	_vec.push_back(L"CHaikuDashState");
	_vec.push_back(L"CHaikuIdleAttackState");
	_vec.push_back(L"CHaikuIdleState");
	_vec.push_back(L"CHaikuJumpFallIdleAttackState");
	_vec.push_back(L"CHaikuJumpFallState");
	_vec.push_back(L"CHaikuJumpRiseDownAttackState");
	_vec.push_back(L"CHaikuJumpRiseIdleAttackState");
	_vec.push_back(L"CHaikuJumpRiseState");
	_vec.push_back(L"CHaikuJumpRiseUpAttackState");
	_vec.push_back(L"CHaikuWalkState");
	_vec.push_back(L"CNuttyDetectState");
	_vec.push_back(L"CNuttyDieState");
	_vec.push_back(L"CNuttyPatrolState");
	_vec.push_back(L"CNuttyTraceState");
	_vec.push_back(L"CTestNextState");
	_vec.push_back(L"CTestState");
	_vec.push_back(L"CTiredTireDieState");
	_vec.push_back(L"CTiredTireIdleState");
}

CState * CStateMgr::GetState(const wstring& _strStateClassName)
{
	if (L"CHaikuAttackEndState" == _strStateClassName)
		return new CHaikuAttackEndState;
	if (L"CHaikuDashState" == _strStateClassName)
		return new CHaikuDashState;
	if (L"CHaikuIdleAttackState" == _strStateClassName)
		return new CHaikuIdleAttackState;
	if (L"CHaikuIdleState" == _strStateClassName)
		return new CHaikuIdleState;
	if (L"CHaikuJumpFallIdleAttackState" == _strStateClassName)
		return new CHaikuJumpFallIdleAttackState;
	if (L"CHaikuJumpFallState" == _strStateClassName)
		return new CHaikuJumpFallState;
	if (L"CHaikuJumpRiseDownAttackState" == _strStateClassName)
		return new CHaikuJumpRiseDownAttackState;
	if (L"CHaikuJumpRiseIdleAttackState" == _strStateClassName)
		return new CHaikuJumpRiseIdleAttackState;
	if (L"CHaikuJumpRiseState" == _strStateClassName)
		return new CHaikuJumpRiseState;
	if (L"CHaikuJumpRiseUpAttackState" == _strStateClassName)
		return new CHaikuJumpRiseUpAttackState;
	if (L"CHaikuWalkState" == _strStateClassName)
		return new CHaikuWalkState;
	if (L"CNuttyDetectState" == _strStateClassName)
		return new CNuttyDetectState;
	if (L"CNuttyDieState" == _strStateClassName)
		return new CNuttyDieState;
	if (L"CNuttyPatrolState" == _strStateClassName)
		return new CNuttyPatrolState;
	if (L"CNuttyTraceState" == _strStateClassName)
		return new CNuttyTraceState;
	if (L"CTestNextState" == _strStateClassName)
		return new CTestNextState;
	if (L"CTestState" == _strStateClassName)
		return new CTestState;
	if (L"CTiredTireDieState" == _strStateClassName)
		return new CTiredTireDieState;
	if (L"CTiredTireIdleState" == _strStateClassName)
		return new CTiredTireIdleState;
	return nullptr;
}

CState * CStateMgr::GetState(UINT _iStateType)
{
	switch (_iStateType)
	{
	case (UINT)STATE_TYPE::HAIKUATTACKENDSTATE:
		return new CHaikuAttackEndState;
		break;
	case (UINT)STATE_TYPE::HAIKUDASHSTATE:
		return new CHaikuDashState;
		break;
	case (UINT)STATE_TYPE::HAIKUIDLEATTACKSTATE:
		return new CHaikuIdleAttackState;
		break;
	case (UINT)STATE_TYPE::HAIKUIDLESTATE:
		return new CHaikuIdleState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPFALLIDLEATTACKSTATE:
		return new CHaikuJumpFallIdleAttackState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPFALLSTATE:
		return new CHaikuJumpFallState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPRISEDOWNATTACKSTATE:
		return new CHaikuJumpRiseDownAttackState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPRISEIDLEATTACKSTATE:
		return new CHaikuJumpRiseIdleAttackState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPRISESTATE:
		return new CHaikuJumpRiseState;
		break;
	case (UINT)STATE_TYPE::HAIKUJUMPRISEUPATTACKSTATE:
		return new CHaikuJumpRiseUpAttackState;
		break;
	case (UINT)STATE_TYPE::HAIKUWALKSTATE:
		return new CHaikuWalkState;
		break;
	case (UINT)STATE_TYPE::NUTTYDETECTSTATE:
		return new CNuttyDetectState;
		break;
	case (UINT)STATE_TYPE::NUTTYDIESTATE:
		return new CNuttyDieState;
		break;
	case (UINT)STATE_TYPE::NUTTYPATROLSTATE:
		return new CNuttyPatrolState;
		break;
	case (UINT)STATE_TYPE::NUTTYTRACESTATE:
		return new CNuttyTraceState;
		break;
	case (UINT)STATE_TYPE::TESTNEXTSTATE:
		return new CTestNextState;
		break;
	case (UINT)STATE_TYPE::TESTSTATE:
		return new CTestState;
		break;
	case (UINT)STATE_TYPE::TIREDTIREDIESTATE:
		return new CTiredTireDieState;
		break;
	case (UINT)STATE_TYPE::TIREDTIREIDLESTATE:
		return new CTiredTireIdleState;
		break;
	}
	return nullptr;
}

const wchar_t * CStateMgr::GetStateClassName(CState * _pState)
{
	switch ((STATE_TYPE)_pState->GetStateType())
	{
	case STATE_TYPE::HAIKUATTACKENDSTATE:
		return L"CHaikuAttackEndState";
		break;

	case STATE_TYPE::HAIKUDASHSTATE:
		return L"CHaikuDashState";
		break;

	case STATE_TYPE::HAIKUIDLEATTACKSTATE:
		return L"CHaikuIdleAttackState";
		break;

	case STATE_TYPE::HAIKUIDLESTATE:
		return L"CHaikuIdleState";
		break;

	case STATE_TYPE::HAIKUJUMPFALLIDLEATTACKSTATE:
		return L"CHaikuJumpFallIdleAttackState";
		break;

	case STATE_TYPE::HAIKUJUMPFALLSTATE:
		return L"CHaikuJumpFallState";
		break;

	case STATE_TYPE::HAIKUJUMPRISEDOWNATTACKSTATE:
		return L"CHaikuJumpRiseDownAttackState";
		break;

	case STATE_TYPE::HAIKUJUMPRISEIDLEATTACKSTATE:
		return L"CHaikuJumpRiseIdleAttackState";
		break;

	case STATE_TYPE::HAIKUJUMPRISESTATE:
		return L"CHaikuJumpRiseState";
		break;

	case STATE_TYPE::HAIKUJUMPRISEUPATTACKSTATE:
		return L"CHaikuJumpRiseUpAttackState";
		break;

	case STATE_TYPE::HAIKUWALKSTATE:
		return L"CHaikuWalkState";
		break;

	case STATE_TYPE::NUTTYDETECTSTATE:
		return L"CNuttyDetectState";
		break;

	case STATE_TYPE::NUTTYDIESTATE:
		return L"CNuttyDieState";
		break;

	case STATE_TYPE::NUTTYPATROLSTATE:
		return L"CNuttyPatrolState";
		break;

	case STATE_TYPE::NUTTYTRACESTATE:
		return L"CNuttyTraceState";
		break;

	case STATE_TYPE::TESTNEXTSTATE:
		return L"CTestNextState";
		break;

	case STATE_TYPE::TESTSTATE:
		return L"CTestState";
		break;

	case STATE_TYPE::TIREDTIREDIESTATE:
		return L"CTiredTireDieState";
		break;

	case STATE_TYPE::TIREDTIREIDLESTATE:
		return L"CTiredTireIdleState";
		break;

	}
	return nullptr;
}