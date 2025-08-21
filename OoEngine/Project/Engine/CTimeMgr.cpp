#include "pch.h"
#include "CTimeMgr.h"
#include "CEngine.h"
#include "CLevelMgr.h"
#include "CLevel.h"

CTimeMgr::CTimeMgr()
	: m_Frequency{}
	, m_PrevCount{}
	, m_CurCount{}
	, m_Time(0.f)
	, m_Time_Engine(0.f)
	, m_AccTime(0.f)
	, m_DTClamping(false)
{

}

CTimeMgr::~CTimeMgr()
{
}

void CTimeMgr::init()
{
	// 초당 카운트 수
	QueryPerformanceFrequency(&m_Frequency);

	QueryPerformanceCounter(&m_PrevCount);
}

void CTimeMgr::tick()
{
	QueryPerformanceCounter(&m_CurCount);

	// DT = (현재 카운트 - 이전 카운트) / 초당 카운트
	// 이전 프레임과 현재 프레임 사이의 경과된 시간을 초 단위로 변환한 값
	m_DeltaTime_Engine = m_DeltaTime = float(m_CurCount.QuadPart - m_PrevCount.QuadPart) / float(m_Frequency.QuadPart);

	CLevel* pLevel = CUR_LEVEL;
	// 레벨이 없거나, 레벨이 STOP, PAUSE 일 때
	if (nullptr == pLevel || pLevel->GetState() != LEVEL_STATE::PLAY)
	{
		m_DeltaTime = 0.f;
	}

	m_PrevCount = m_CurCount;

	m_Time += m_DeltaTime;
	m_Time_Engine += m_DeltaTime_Engine;
	m_AccTime += m_DeltaTime;
	++m_iCall;

	// DT 보정
	if ((1.f / 60.f) < m_DeltaTime)
	{
		m_DeltaTime = (1.f / 60.f);
		m_DTClamping = true;
	}


	// 시간 누적 ==> 1초마다 if 구문 실행
	//TODO: window title이 아니라 imgui에서 볼 수 있게 바꾸기
	if (1.f <= m_AccTime)
	{
		wchar_t szText[50] = {};

		if(m_DTClamping)
			swprintf_s(szText, 50, L"DeltaTime : %f, FPS : %d, 60으로 고정중", m_DeltaTime, m_iCall);
		else
			swprintf_s(szText, 50, L"DeltaTime : %f, FPS : %d", m_DeltaTime, m_iCall);

		SetWindowText(CEngine::GetInst()->GetMainWind(), szText);

		m_iCall = 0;
		m_AccTime -= 1.f;
	}

	m_DTClamping = false;

	g_GlobalData.g_dt = m_DeltaTime;
	g_GlobalData.g_time += m_DeltaTime;

	g_GlobalData.g_dt_engine = m_DeltaTime_Engine;
	g_GlobalData.g_time_engine = m_Time_Engine;
}