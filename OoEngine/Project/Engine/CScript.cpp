#include "pch.h"
#include "CScript.h"
#include "CPrefab.h"

CScript::CScript()
	:CComponent(COMPONENT_TYPE::SCRIPT)
{
}

CScript::~CScript()
{
}


CGameObject* CScript::Instantiate(Ptr<CPrefab> _Prefab, int _LayerIdx, const Vec3& _WorldPos)
{
	CGameObject* pInst = _Prefab->Instantiate();
	pInst->Transform()->SetRelativePos(_WorldPos);

	GamePlayStatic::SpawnGameObject(pInst, _LayerIdx);

	return pInst;
}
