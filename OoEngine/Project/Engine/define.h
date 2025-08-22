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
#define ENGINE_DT	CTimeMgr::GetInst()->GetDeltaTime_Engine()

#define KEY_CHECK(Key, State) CKeyMgr::GetInst()->GetKeyState(Key) == State

#define KEY_TAP(Key)		KEY_CHECK(Key, TAP)
#define KEY_PRESSED(Key)	KEY_CHECK(Key, PRESSED)
#define KEY_RELEASED(Key)	KEY_CHECK(Key, RELEASED)
#define KEY_NONE(Key)		KEY_CHECK(Key, NONE)

#define LAYER_MAX 32

#define CUR_LEVEL CLevelMgr::GetInst()->GetCurLevel()

#define CLONE(Type) virtual Type* Clone() { return new Type(*this); }
#define CLONE_DISABLE(Type) virtual Type* Clone() { return nullptr; }\
						private:\
						Type(const Type& _Other) = delete;
// 복사 생성자를 삭제하고 private 처리해서 Clone()을 막음.
// CLONE_DISABLE은 꼭 생성자,소멸자들과는 다른 범위에서 사용하기.

#define TO_RAD(x) DirectX::XMConvertToRadians(x)
#define TO_DEG(x) DirectX::XMConvertToDegrees(x)