#include "pch.h"
#include "CScriptMgr.h"

#include "CBackgroundScript.h"
#include "CCameraMoveScript.h"
#include "CHaikuScript.h"
#include "CHaikuSwordScript.h"
#include "CMainCameraScript.h"
#include "CMissileScript.h"
#include "CNewScript.h"
#include "CNuttyScript.h"
#include "CPlatformScript.h"
#include "CPlayerScript.h"
#include "CTiredTireScript.h"

void CScriptMgr::GetScriptInfo(vector<wstring>& _vec)
{
	_vec.push_back(L"CBackgroundScript");
	_vec.push_back(L"CCameraMoveScript");
	_vec.push_back(L"CHaikuScript");
	_vec.push_back(L"CHaikuSwordScript");
	_vec.push_back(L"CMainCameraScript");
	_vec.push_back(L"CMissileScript");
	_vec.push_back(L"CNewScript");
	_vec.push_back(L"CNuttyScript");
	_vec.push_back(L"CPlatformScript");
	_vec.push_back(L"CPlayerScript");
	_vec.push_back(L"CTiredTireScript");
}

CScript * CScriptMgr::GetScript(const wstring& _strScriptName)
{
	if (L"CBackgroundScript" == _strScriptName)
		return new CBackgroundScript;
	if (L"CCameraMoveScript" == _strScriptName)
		return new CCameraMoveScript;
	if (L"CHaikuScript" == _strScriptName)
		return new CHaikuScript;
	if (L"CHaikuSwordScript" == _strScriptName)
		return new CHaikuSwordScript;
	if (L"CMainCameraScript" == _strScriptName)
		return new CMainCameraScript;
	if (L"CMissileScript" == _strScriptName)
		return new CMissileScript;
	if (L"CNewScript" == _strScriptName)
		return new CNewScript;
	if (L"CNuttyScript" == _strScriptName)
		return new CNuttyScript;
	if (L"CPlatformScript" == _strScriptName)
		return new CPlatformScript;
	if (L"CPlayerScript" == _strScriptName)
		return new CPlayerScript;
	if (L"CTiredTireScript" == _strScriptName)
		return new CTiredTireScript;
	return nullptr;
}

CScript * CScriptMgr::GetScript(UINT _iScriptType)
{
	switch (_iScriptType)
	{
	case (UINT)SCRIPT_TYPE::BACKGROUNDSCRIPT:
		return new CBackgroundScript;
		break;
	case (UINT)SCRIPT_TYPE::CAMERAMOVESCRIPT:
		return new CCameraMoveScript;
		break;
	case (UINT)SCRIPT_TYPE::HAIKUSCRIPT:
		return new CHaikuScript;
		break;
	case (UINT)SCRIPT_TYPE::HAIKUSWORDSCRIPT:
		return new CHaikuSwordScript;
		break;
	case (UINT)SCRIPT_TYPE::MAINCAMERASCRIPT:
		return new CMainCameraScript;
		break;
	case (UINT)SCRIPT_TYPE::MISSILESCRIPT:
		return new CMissileScript;
		break;
	case (UINT)SCRIPT_TYPE::NEWSCRIPT:
		return new CNewScript;
		break;
	case (UINT)SCRIPT_TYPE::NUTTYSCRIPT:
		return new CNuttyScript;
		break;
	case (UINT)SCRIPT_TYPE::PLATFORMSCRIPT:
		return new CPlatformScript;
		break;
	case (UINT)SCRIPT_TYPE::PLAYERSCRIPT:
		return new CPlayerScript;
		break;
	case (UINT)SCRIPT_TYPE::TIREDTIRESCRIPT:
		return new CTiredTireScript;
		break;
	}
	return nullptr;
}

const wchar_t * CScriptMgr::GetScriptName(CScript * _pScript)
{
	switch ((SCRIPT_TYPE)_pScript->GetScriptType())
	{
	case SCRIPT_TYPE::BACKGROUNDSCRIPT:
		return L"CBackgroundScript";
		break;

	case SCRIPT_TYPE::CAMERAMOVESCRIPT:
		return L"CCameraMoveScript";
		break;

	case SCRIPT_TYPE::HAIKUSCRIPT:
		return L"CHaikuScript";
		break;

	case SCRIPT_TYPE::HAIKUSWORDSCRIPT:
		return L"CHaikuSwordScript";
		break;

	case SCRIPT_TYPE::MAINCAMERASCRIPT:
		return L"CMainCameraScript";
		break;

	case SCRIPT_TYPE::MISSILESCRIPT:
		return L"CMissileScript";
		break;

	case SCRIPT_TYPE::NEWSCRIPT:
		return L"CNewScript";
		break;

	case SCRIPT_TYPE::NUTTYSCRIPT:
		return L"CNuttyScript";
		break;

	case SCRIPT_TYPE::PLATFORMSCRIPT:
		return L"CPlatformScript";
		break;

	case SCRIPT_TYPE::PLAYERSCRIPT:
		return L"CPlayerScript";
		break;

	case SCRIPT_TYPE::TIREDTIRESCRIPT:
		return L"CTiredTireScript";
		break;

	}
	return nullptr;
}