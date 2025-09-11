#include "pch.h"
#include "CStateMgr.h"

#include "CTestState.h"

CTestState::CTestState()
	:CState(STATE_TYPE::TESTSTATE)
{
}

CTestState::~CTestState()
{
}

void CTestState::finaltick()
{
}

void CTestState::Enter()
{
}

void CTestState::Exit()
{
}