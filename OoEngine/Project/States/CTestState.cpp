#include "pch.h"
#include "CTestState.h"

CTestState::CTestState()
	:CState(STATE_TYPE::TESTSTATE)
	, test(1)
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

void CTestState::SaveToFile(FILE* _File)
{
	fwrite(&test, sizeof(int), 1, _File);
}

void CTestState::LoadFromFile(FILE* _File)
{
	fread(&test, sizeof(int), 1, _File);
}