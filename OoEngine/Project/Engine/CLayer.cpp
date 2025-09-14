#include "pch.h"
#include "CLayer.h"

#include "CGameObject.h"
#include "CGC.h"

CLayer::CLayer()
	: m_iLayerNum(-1)
{
}

CLayer::~CLayer()
{
	Delete_Vec(m_vecParentGO);
}

void CLayer::begin()
{
	for (size_t i = 0; i < m_vecParentGO.size(); ++i)
	{
		m_vecParentGO[i]->begin();
	}
}

void CLayer::tick()
{
	for (size_t i = 0; i < m_vecParentGO.size(); ++i)
	{
		m_vecParentGO[i]->tick();
	}
}

void CLayer::finaltick()
{
	// 최상위 부모의 Finaltick 먼저 시작
	vector<CGameObject*>::iterator iter = m_vecParentGO.begin();

	for (; iter != m_vecParentGO.end(); )
	{
		(*iter)->finaltick();

		if ((*iter)->IsDead())
		{
			CGC::GetInst()->Add(*iter);
			iter = m_vecParentGO.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void CLayer::AddObject_Load(CGameObject* _Object, bool _bMove)
{
	assert(!(m_iLayerNum != _Object->m_iLayerNum));

	// 최상위 부모 오브젝트인 경우.
	if (nullptr == _Object->GetParent())
	{
		// 최상위 부모 오브젝트는 m_vecParent 에서 가리키도록 한다.
		m_vecParentGO.push_back(_Object);
	}

	// 자식 오브젝트는 부모 오브젝트가 관련 Load 진행
}

void CLayer::AddObject(CGameObject* _Object, bool _bChildLayerMove)
{
	// 최상위 부모GO인 경우 (부모GO가 없어요)
	if (nullptr == _Object->GetParent())
	{
		// 기존 레이어의 Parent 벡터에서 제거되어야 함.
		_Object->DisconnectWithLayer();

		// 최상위 부모GO는 m_vecParent 에서 가리키도록 한다.
		m_vecParentGO.push_back(_Object);
	}

	// _bMove : true  - 레이어에 입력되는 GO가 자식이 있는 경우, 자식까지 모두 같은 레이어로 넘어온다.
	// _bMove : false - 레이어에 입력되는 GO의 자식은 해당 레이어로 같이 넘어오지 않는다. 
	//					단 자식GO가 레이어 무소속일 땐(-1), 같은 레이어로 넘어온다.
	
	// GO가 자식이 있다면

	// GO의 소속을 현재 레이어로 변경	
	list<CGameObject*> queue;
	queue.push_back(_Object);

	// 레이어에 입력되는 오브젝트 포함, 그 밑에 달린 자식들까지 모두 확인
	while (!queue.empty())
	{
		CGameObject* pObject = queue.front();
		queue.pop_front();

		for (size_t i = 0; i < pObject->m_vecChild.size(); ++i) // GO의 자식들도 큐에 담음
		{
			queue.push_back(pObject->m_vecChild[i]);
		}

		if (pObject == _Object)
		{
			pObject->m_iLayerNum = m_iLayerNum;
		}
		else
		{
			if (_bChildLayerMove) // 부모를 따라서 해당 레이어소속으로 변경
			{
				pObject->m_iLayerNum = m_iLayerNum;
			}
			else if (-1 == pObject->m_iLayerNum) // _bMove 가 false 경우에도, 무소속이면 부모의 Idx를 따라감.
			{
				pObject->m_iLayerNum = m_iLayerNum;
			}
			else
			{
				//TODO !? ????
			}
		}
	}
}

void CLayer::RemoveGOInLayer(CGameObject* _Object)
{
	assert(!(-1 == _Object->m_iLayerNum || _Object->m_iLayerNum != m_iLayerNum));

	// 부모 GO가 있는 경우
	if (nullptr != _Object->GetParent())
	{
		_Object->m_iLayerNum = -1;
		return;
	}

	// 최상위 부모 GO인 경우
	else
	{
		vector<CGameObject*>::iterator iter = m_vecParentGO.begin();
		for (; iter != m_vecParentGO.end(); ++iter)
		{
			if (*iter == _Object)
			{
				m_vecParentGO.erase(iter);
				_Object->m_iLayerNum = -1;
				return;
			}
		}
	}
	assert(nullptr);
}
