#include "pch.h"
#include "CStateMgr.h"

#include "CTestState.h"

void CStateMgr::GetStateInfo(vector<wstring>& _vec)
{
	_vec.push_back(L"CTestState");
}

CState * CStateMgr::GetState(const wstring& _strStateName)
{
	if (L"CTestState" == _strStateName)
		return new CTestState;
	return nullptr;
}

CState * CStateMgr::GetState(UINT _iStateType)
{
	switch (_iStateType)
	{
	case (UINT)STATE_TYPE::TESTSTATE:
		return new CTestState;
		break;
	}
	return nullptr;
}

const wchar_t * CStateMgr::GetStateName(CState * _pState)
{
	switch ((STATE_TYPE)_pState->GetStateType())
	{
	case STATE_TYPE::TESTSTATE:
		return L"CTestState";
		break;

	}
	return nullptr;
}