#include "pch.h"
#include "CLevel.h"

#include "CLayer.h"

CLevel::CLevel()
	: m_arrLayers{}
{
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i] = new CLayer;
		m_arrLayers[i]->m_iLayerNum = i;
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
