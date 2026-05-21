#pragma once

#include <vector>
#include <string>

enum STATE_TYPE
{
	HAIKUATTACKENDSTATE,
	HAIKUDASHSTATE,
	HAIKUIDLEATTACKSTATE,
	HAIKUIDLESTATE,
	HAIKUJUMPFALLIDLEATTACKSTATE,
	HAIKUJUMPFALLSTATE,
	HAIKUJUMPRISEIDLEATTACKSTATE,
	HAIKUJUMPRISESTATE,
	HAIKUJUMPRISEUPATTACKSTATE,
	HAIKUWALKSTATE,
	NUTTYDETECTSTATE,
	NUTTYDIESTATE,
	NUTTYPATROLSTATE,
	NUTTYTRACESTATE,
	TESTNEXTSTATE,
	TESTSTATE,
	TIREDTIREDIESTATE,
	TIREDTIREIDLESTATE,
};

using namespace std;

class CState;

class CStateMgr
{
public:
	static void GetStateInfo(vector<wstring>& _vec);
	static CState * GetState(const wstring& _strStateClassName);
	static CState * GetState(UINT _iStateType);
	static const wchar_t * GetStateClassName(CState * _pState);
};
