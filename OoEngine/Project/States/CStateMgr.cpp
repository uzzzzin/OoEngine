#include "pch.h"
#include "CStateMgr.h"

#include "CTestNextState.h"
#include "CTestState.h"

void CStateMgr::GetStateInfo(vector<wstring>& _vec)
{
	_vec.push_back(L"CTestNextState");
	_vec.push_back(L"CTestState");
}

CState * CStateMgr::GetState(const wstring& _strStateClassName)
{
	if (L"CTestNextState" == _strStateClassName)
		return new CTestNextState;
	if (L"CTestState" == _strStateClassName)
		return new CTestState;
	return nullptr;
}

CState * CStateMgr::GetState(UINT _iStateType)
{
	switch (_iStateType)
	{
	case (UINT)STATE_TYPE::TESTNEXTSTATE:
		return new CTestNextState;
		break;
	case (UINT)STATE_TYPE::TESTSTATE:
		return new CTestState;
		break;
	}
	return nullptr;
}

const wchar_t * CStateMgr::GetStateClassName(CState * _pState)
{
	switch ((STATE_TYPE)_pState->GetStateType())
	{
	case STATE_TYPE::TESTNEXTSTATE:
		return L"CTestNextState";
		break;

	case STATE_TYPE::TESTSTATE:
		return L"CTestState";
		break;

	}
	return nullptr;
}