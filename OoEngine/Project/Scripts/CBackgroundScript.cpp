#include "pch.h"
#include "CBackgroundScript.h"

#include <Engine/CRenderMgr.h>

CBackgroundScript::CBackgroundScript()
	: CScript(SCRIPT_TYPE::BACKGROUNDSCRIPT)
	, m_fRatio(0.f)
{
    AddScriptProperty(PROPERTY_TYPE::FLOAT, "Parallax Ratio", &m_fRatio);
}

CBackgroundScript::~CBackgroundScript()
{
}

void CBackgroundScript::begin()
{
	// 시작할 때 내 원래 위치를 기억해둠.
	m_fStartX = GetOwner()->Transform()->GetRelativePos().x;
}

void CBackgroundScript::tick()
{
    float fCamX = CRenderMgr::GetInst()->GetRegisteredCamera()[0]->GetOwner()->Transform()->GetRelativePos().x;

    // 원래 위치 + (카메라 이동 거리 * 비율)
    float fNewX = m_fStartX + (fCamX * m_fRatio);

    Vec3 vPos = GetOwner()->Transform()->GetRelativePos();
    vPos.x = fNewX; // X좌표만 갱신

    GetOwner()->Transform()->SetRelativePos(vPos);
}

void CBackgroundScript::SaveToFile(FILE* _File)
{
    fwrite(&m_fRatio, sizeof(float), 1, _File);
}

void CBackgroundScript::LoadFromFile(FILE* _File)
{
    fread(&m_fRatio, sizeof(float), 1, _File);
}