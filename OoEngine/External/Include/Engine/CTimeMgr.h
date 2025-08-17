#pragma once

class CTimeMgr
	: public CSingleton<CTimeMgr>
{
	SINGLETON(CTimeMgr)
private:
	// Larget Integer => 8바이트 long long 타입 정수로 취급

	LARGE_INTEGER	m_Frequency;	// 초딩 카운트 수
	LARGE_INTEGER	m_PrevCount;	// 이전 프레임의 카운트 수
	LARGE_INTEGER	m_CurCount;		// 현재 카운트 수

	float			m_DeltaTime;			// 1프레임 동작하는데에 걸린 시간 (Level Contents 용도)
	float			m_DeltaTime_Engine;     // 에디터용 전체 DeltaTime
							
	float			m_Time;			// 게임 PLAY중 전체 실행 시간 (누적 시간)
	float			m_Time_Engine;  // 엔진 전체 실행 시간 (누적 시간)
	
	float			m_AccTime;		// FPS 계산을 위한 1초 측정 누적 시간

	UINT			m_iCall;		// FPS

	bool			m_DTClamping;	// DT 보정하는 중인지 아닌지에 대한 bool값(보여주기 용도)

public:
	float GetDeltaTime() { return m_DeltaTime; }
	float GetDeltaTime_Engine() { return m_DeltaTime_Engine; }

public:
	void init();
	void tick();
};

