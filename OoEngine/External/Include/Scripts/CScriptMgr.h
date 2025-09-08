#pragma once

enum SCRIPT_TYPE
{
	CAMERAMOVE,
	MISSILE,
	PLAYER,
};

class CScript;

class CScriptMgr
{
public:
	// 이 프로젝트에 들어있는 모든 스크립트들의 (클래스)이름을 인자로 넣은 벡터에 담아주는 함수
	static void GetScriptsName(vector<string>& _vecClassName);
	
	// 스크립트 포인터(클래스)가 인자로 들어오게 되면 클래스 이름(타입?)을 반환해주는 함수
	static string GetScriptName(CScript* _Script);

	// Script (클래스)이름이 인자로 들어오고 그 이름에 해당하는 Script클래스를 반환해주는 함수
	static CScript* GetScript(const string& _scriptClassName);

		
};