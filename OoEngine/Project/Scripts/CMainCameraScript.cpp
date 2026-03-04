#include "pch.h"
#include "CMainCameraScript.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
//#include <Engine/CLayer.h>

CMainCameraScript::CMainCameraScript()
	: CScript(SCRIPT_TYPE::MAINCAMERASCRIPT)
	, m_CamType(MAIN_CAMERA_TYPE::TRACE)
{
}

CMainCameraScript::~CMainCameraScript()
{
}

void CMainCameraScript::begin()
{
	// 카메라 추적 타겟을 Haiku로 설정
	m_TraceTarget = CUR_LEVEL->FindGOByName(L"Haiku");

	if (MAIN_CAMERA_TYPE::TRACE == m_CamType)
	{
		GetOwner()->Camera()->SetWidth(420.f);
		m_Offset.y = 40.f;
		m_Offset.z = -500.f;
	}
}

void CMainCameraScript::tick()
{
	switch(m_CamType)
	{
	case MAIN_CAMERA_TYPE::TRACE:
	{
		if (nullptr != m_TraceTarget)
		{
			// 타겟 위치를 가져와 Offset을 적용하고 카메라 위치도 그 위치로 세팅해줌
			Vec3 vPos = m_TraceTarget->Transform()->GetRelativePos();
			vPos += m_Offset;
			GetOwner()->Transform()->SetRelativePos(vPos);
		}
	}
	break;

	case MAIN_CAMERA_TYPE::FIXED:
	{

	}
	break;

	case MAIN_CAMERA_TYPE::NONE:
	{

	}
	break;

	}
}

void CMainCameraScript::SaveToFile(FILE* _File)
{
}

void CMainCameraScript::LoadFromFile(FILE* _File)
{
}