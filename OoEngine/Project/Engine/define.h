#pragma once

#define SINGLETON(classtype)  	private:\
								classtype();\
								classtype(const classtype& _origin) = delete;\
								~classtype();\
							friend class CSingleton<classtype>;

#define DEVICE CDevice::GetInst()->GetDevice()
#define CONTEXT CDevice::GetInst()->GetContext()
#define GET_CONSTBUFFER(cb_type)	CDevice::GetInst()->GetConstBuffer(cb_type)

#define SET_D3D_DEBUG_NAME(obj, name) \
	   SetD3DDebugName(obj, name)

#define DT	CTimeMgr::GetInst()->GetDeltaTime()

#define KEY_CHECK(Key, State) CKeyMgr::GetInst()->GetKeyState(Key) == State

#define KEY_TAP(Key)		KEY_CHECK(Key, TAP)
#define KEY_PRESSED(Key)	KEY_CHECK(Key, PRESSED)
#define KEY_RELEASED(Key)	KEY_CHECK(Key, RELEASED)
#define KEY_NONE(Key)		KEY_CHECK(Key, NONE)

#define LAYER_MAX 32

#define CUR_LEVEL CLevelMgr::GetInst()->GetCurLevel()