#include "pch.h"

#include "CLevelMgr.h"
#include "CRenderMgr.h"
#include "CLevel.h"
#include "CLayer.h"
#include "CGameObject.h"

CLevel::CLevel()
	: m_arrLayers{}
	, m_State(LEVEL_STATE::STOP)
{
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i] = new CLayer;
		m_arrLayers[i]->m_iLayerNum = i;
		m_arrLayers[i]->SetName(std::to_wstring(i)); // 기본으로 레이어 번호가 들어가 있도록 함.
	}
}

CLevel::~CLevel()
{
	Delete_Array(m_arrLayers);
}


void CLevel::clear()
{
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i]->m_vecLayerGO.clear();
	}
}

void CLevel::begin()
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i]->begin();
	}
}

void CLevel::tick()
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i]->tick();
	}
}

void CLevel::finaltick()
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i]->finaltick();
	}
}

void CLevel::AddObject(CGameObject* _Object, int _LayerIdx, bool _bChildLayerMove)
{
	m_arrLayers[_LayerIdx]->AddObject(_Object, _bChildLayerMove);
}

void CLevel::AddObject(CGameObject* _Object, wstring _strLayerName, bool _bChildLayerMove)
{
	CLayer* pLayer = GetLayer(_strLayerName);
	if (nullptr == pLayer)
		return;

	pLayer->AddObject(_Object, _bChildLayerMove);
}

CLayer* CLevel::GetLayer(const wstring& _strLayerName)
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		if (_strLayerName == m_arrLayers[i]->GetName())
		{
			return m_arrLayers[i];
		}
	}
	return nullptr;
}

CGameObject* CLevel::FindGOByName(const wstring& _Name)
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		const vector<CGameObject*>& vecGOs = m_arrLayers[i]->GetLayerObjects();

		for (int j = 0; j < vecGOs.size(); ++j)
		{
			if (_Name == vecGOs[j]->GetName())
			{
				return vecGOs[j];
			}
		}
	}

	return nullptr;
}

void CLevel::FindGOByName(const wstring& _Name, vector<CGameObject*>& _vecObj)
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		const vector<CGameObject*>& vecGOs = m_arrLayers[i]->GetLayerObjects();

		for (int j = 0; j < vecGOs.size(); ++j)
		{
			if (_Name == vecGOs[j]->GetName())
			{
				_vecObj.push_back(vecGOs[j]);
			}
		}
	}
}

void CLevel::FindGOByComponent(COMPONENT_TYPE _Type, vector<CGameObject*>& _vecObj)
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		const vector<CGameObject*>& vecGOs = m_arrLayers[i]->GetLayerObjects();

		for (int j = 0; j < vecGOs.size(); ++j)
		{
			if (vecGOs[j]->GetComponent(_Type))
			{
				_vecObj.push_back(vecGOs[j]);
			}
		}
	}
}

void CLevel::ChangeState(LEVEL_STATE _NextState)
{
	// STOP, PAUSE 로 State가 변경됨. => 렌더 모드는 EDITOR MODE로 변경
	if (LEVEL_STATE::STOP == _NextState || LEVEL_STATE::PAUSE == _NextState)
	{
		CRenderMgr::GetInst()->ChangeRenderMode(RENDER_MODE::EDITOR);
	}

	// State 변화가 없으면 return
	if(m_State == _NextState)
		return;

	// 현재 STOP -> PAUSE로 전환은 이루어지면 안 됨.
	//TODO 유연한 처리 필요
	assert(!(LEVEL_STATE::STOP == m_State && LEVEL_STATE::PAUSE == _NextState));

	// STOP->PLAY : 레벨 시작
	if (LEVEL_STATE::STOP == m_State && LEVEL_STATE::PLAY == _NextState)
	{
		begin();
	}

	// STOP, PAUSE 였는데 -> PLAY 상태로 변경될 예정
	// => 렌더 모드가 PLAY MODE로 변경되어야 함.
	if ((LEVEL_STATE::STOP == m_State || LEVEL_STATE::PAUSE == m_State) && LEVEL_STATE::PLAY == _NextState)
	{
		CRenderMgr::GetInst()->ChangeRenderMode(RENDER_MODE::PLAY);
	}

	m_State = _NextState;
}