#include "pch.h"
#include "CLevel.h"

#include "CLayer.h"

CLevel::CLevel()
	: m_arrLayers{}
{
	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i] = new CLayer;
	}
}

CLevel::~CLevel()
{
	Delete_Array(m_arrLayers);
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

void CLevel::render()
{
	for (int i = 0; i < LAYER_MAX; ++i)
	{
		m_arrLayers[i]->render();
	}
}

void CLevel::AddObject(CGameObject* _Object, int _LayerIdx)
{
	m_arrLayers[_LayerIdx]->AddObject(_Object);
}
