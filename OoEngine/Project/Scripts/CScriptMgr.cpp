#include "pch.h"
#include "CScriptMgr.h"

#include "CCameraMoveScript.h"
#include "CMissileScript.h"
#include "CPlayerScript.h"

void CScriptMgr::GetScriptsName(vector<string>& _vecClassName)
{
	_vecClassName.push_back("CCameraMoveScript");
	_vecClassName.push_back("CMissileScript");
	_vecClassName.push_back("CPlayerScript");
}

string CScriptMgr::GetScriptName(CScript* _Script)
{
	SCRIPT_TYPE type = (SCRIPT_TYPE)_Script->GetScriptType();

	switch (type)
	{
	case CAMERAMOVE:
		return "CCameraMoveScript";
	case MISSILE:
		return "CMissileScript";
	case PLAYER:
		return "CPlayerScript";
	}

	return string();
}

CScript* CScriptMgr::GetScript(const string& _scriptClassName)
{
	if (_scriptClassName == "CCameraMoveScript")
		return new CCameraMoveScript;

	if (_scriptClassName == "CMissileScript")
		return new CMissileScript;

	if (_scriptClassName == "CPlayerScript")
		return new CPlayerScript;

	return nullptr;
}
