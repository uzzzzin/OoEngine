#include "pch.h"
#include "CNuttyScript.h"

CNuttyScript::CNuttyScript()
	: CScript(SCRIPT_TYPE::NUTTYSCRIPT)
	, m_moveBoundary()
	, m_moveDir(1)
	, m_patrolRange()
	, m_patrolSpeed()
{
	// 에디터 노출
	AddScriptProperty(PROPERTY_TYPE::FLOAT, "Move Boundary", &m_moveBoundary);
	AddScriptProperty(PROPERTY_TYPE::FLOAT, "Patrol Range", &m_patrolRange);
}

CNuttyScript::~CNuttyScript()
{
}

void CNuttyScript::begin()
{
	StateMachine()->GetDynamicFSM()->ChangeState(L"Patrol");
}

void CNuttyScript::tick()
{
}

void CNuttyScript::SaveToFile(FILE* _File)
{
}

void CNuttyScript::LoadFromFile(FILE* _File)
{
}