#include "pch.h"
#include "CGameObject.h"

#include "CComponent.h"
#include "CRenderComponent.h"
#include "CScript.h"

#include "CLevelMgr.h"
#include "CLevel.h"
#include "CLayer.h"

#include "CGC.h"

CGameObject::CGameObject()
	: m_arrComs{}
	, m_RenderCom(nullptr)
	, m_Parent(nullptr)
	, m_iLayerNum(-1) // 무소속
	, m_bDead(false)
{
}

CGameObject::CGameObject(const CGameObject& _Other)
	: CEntity(_Other)
	, m_arrComs{}
	, m_RenderCom(nullptr)
	, m_Parent(nullptr)
	, m_iLayerNum(-1)
	, m_bDead(false) // 금방 태어났음.
{
	// 컴포넌트와 스크립트도 Clone 진행
	for (int i = 0; i < UINT(COMPONENT_TYPE::END); ++i)
	{
		if (nullptr != _Other.m_arrComs[i])
		{
			AddComponent(_Other.m_arrComs[i]->Clone());
		}
	}

	for (size_t i = 0; i < _Other.m_vecScripts.size(); ++i)
	{
		AddComponent(_Other.m_vecScripts[i]->Clone());
	}

	// 재귀처럼 진행됨.
	for (size_t i = 0; i < _Other.m_vecChild.size(); ++i)
	{
		AddChild(_Other.m_vecChild[i]->Clone());
	}
}

CGameObject::~CGameObject()
{
	Delete_Array(m_arrComs);
	Delete_Vec(m_vecScripts);
	Delete_Vec(m_vecChild);
}

void CGameObject::begin()
{
	for (UINT i = 0; i < UINT(COMPONENT_TYPE::END); ++i)
	{
		if (nullptr != m_arrComs[i])
		{
			m_arrComs[i]->begin();
		}
	}

	for (size_t i = 0; i < m_vecScripts.size(); ++i)
	{
		m_vecScripts[i]->begin();
	}

	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		m_vecChild[i]->begin();
	}
}

void CGameObject::tick()
{
	for (UINT i = 0; i < UINT(COMPONENT_TYPE::END); ++i)
	{
		if (nullptr != m_arrComs[i])
		{
			m_arrComs[i]->tick();
		}
	}

	for (size_t i = 0; i < m_vecScripts.size(); ++i)
	{
		m_vecScripts[i]->tick();
	}

	for (size_t i = 0; i < m_vecChild.size(); ++i)
	{
		m_vecChild[i]->tick();
	}
}

void CGameObject::finaltick()
{
	for (UINT i = 0; i < UINT(COMPONENT_TYPE::END); ++i)
	{
		if (nullptr != m_arrComs[i])
		{
			m_arrComs[i]->finaltick();
		}
	}

	// 자신의 레이어에 this_GO를 등록시킨다.
	CLayer* pThisLayer = CLevelMgr::GetInst()->GetCurLevel()->GetLayer(m_iLayerNum);
	pThisLayer->RegisterGameObject(this);

	vector<CGameObject*>::iterator iter = m_vecChild.begin();
	for (; iter != m_vecChild.end();)
	{
		(*iter)->finaltick();

		if ((*iter)->m_bDead)
		{
			CGC::GetInst()->Add(*iter);
			iter = m_vecChild.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void CGameObject::render()
{
	if (nullptr != m_RenderCom)
	{
		m_RenderCom->render();
	}

	//TODO: 자식 오브젝트의 Render는 추후에 수정
	//for (size_t i = 0; i < m_vecChild.size(); ++i)
	//{
	//	m_vecChild[i]->render();
	//}
}


void CGameObject::Destroy()
{
	GamePlayStatic::DestroyGameObject(this);
}

void CGameObject::AddComponent(CComponent* _Component)
{
	assert(_Component);

	COMPONENT_TYPE type = _Component->GetType();

	if (type == COMPONENT_TYPE::SCRIPT)
	{
		// 타입만 Script고 클래스는 Script가 아닐 때
		assert(dynamic_cast<CScript*>(_Component));

		m_vecScripts.push_back((CScript*)_Component);
	}
	else
	{
		// 이미 같은 타입의 컴포넌트를 가졌을 때
		assert(!m_arrComs[(UINT)type]);

		// 추가할 컴포넌트가 렌더 컴포넌트인지 확인
		CRenderComponent* pRenderCom = dynamic_cast<CRenderComponent*>(_Component);
		if (nullptr != pRenderCom) // 렌더 컴포넌트의 한 종류인 상황
		{
			// 이미 RenderComponent를 보유하고 있는 경우에 assert 걸림
			assert(!m_RenderCom);

			m_RenderCom = pRenderCom; // assert에 안 걸렸으니 RenderComponent가 없는 상황
		}
		m_arrComs[(UINT)type] = _Component;
	}
	_Component->m_Owner = this;
}

void CGameObject::RemoveComponent(COMPONENT_TYPE _type)
{
	m_arrComs[(UINT)_type] = nullptr;
}

void CGameObject::RemoveScript(int _scriptType)
{
	for (auto iter = m_vecScripts.begin(); iter != m_vecScripts.end();)
	{
		if (_scriptType == (*iter)->GetScriptType())
		{
			iter = m_vecScripts.erase(iter);
			return;
		}
		else
		{
			++iter;
		}
	}
}

void CGameObject::AddChild(CGameObject* _Child)
{
	if (-1 == _Child->m_iLayerNum)
	{
		// 레벨에 속하지 않았던 오브젝트가 자식으로 들어올때는 부모의 레이어를 따라간다.
		_Child->m_iLayerNum = m_iLayerNum;
	}
	else if(_Child->m_Parent) // 원래 부모가 있었다면, 관계 끊어버림
	{
		int LayerIdx = _Child->DisconnectWithParent();
		_Child->m_iLayerNum = LayerIdx;
	}
	else
	{
		// 자식으로 들어오는 오브젝트가 최상위 부모타입이면,
		// 소속 레이어의 Parent 오브젝트 목록에서 제거되어야 한다.
		// 제거되기 전의 레이어를 유지한다.
		int LayerIdx = _Child->DisconnectWithLayer();
		_Child->m_iLayerNum = LayerIdx;
	}

	// 부모 자식 연결
	_Child->m_Parent = this; 
	m_vecChild.push_back(_Child);
}

void CGameObject::AddChild(CGameObject* _Child, int _ChildIdx)
{
	if (_Child->m_Parent) // 원래 부모가 있었다면, 관계 끊어버림
	{
		_Child->DisconnectWithParent();
	}

	_Child->m_iLayerNum = _ChildIdx;
	_Child->m_Parent = this; // 부모 자식 연결
	m_vecChild.push_back(_Child);
}

void CGameObject::AddChild_Load(CGameObject* _Child)
{
	// 부모 자식 연결
	_Child->m_Parent = this;
	m_vecChild.push_back(_Child);
}

int CGameObject::DisconnectWithParent() // 내 윗층에 있는 GO와 관계를 끊겠어요
{
	if (nullptr == m_Parent)
		return -1;

	bool bSuccess = false;
	vector<CGameObject*>::iterator iter = m_Parent->m_vecChild.begin();

	for (; iter != m_Parent->m_vecChild.end(); ++iter)
	{
		if (*iter == this)
		{
			m_Parent->m_vecChild.erase(iter);
			m_Parent = nullptr;
			bSuccess = true;
			break;
		}
	}

	// 자식 GO는 부모를 지정했는데, 부모GO가 자식을 모르는 경우
	if(false ==bSuccess)
		assert(nullptr);

	int layeridx = m_iLayerNum;

	m_iLayerNum = -1;

	return layeridx;
}

int CGameObject::DisconnectWithLayer()
{
	if (-1 == m_iLayerNum)
		return -1;

	CLevel* pCurLevel = CUR_LEVEL;
	CLayer* pThisLayer = pCurLevel->GetLayer(m_iLayerNum);

	int LayerIdx = m_iLayerNum;
	pThisLayer->RemoveGOInLayer(this);
	return LayerIdx;
}

bool CGameObject::IsAncestor(CGameObject* _GO)
{
	CGameObject* pAncestor = m_Parent;

	while(nullptr != pAncestor)
	{
		if (_GO == pAncestor)
			return true;

		pAncestor = pAncestor->GetParent();
	}

	return false;
}

void CGameObject::ChangeLayer(int _LayerIdx)
{
	// 일단 현재 레이어와 연결을 끊어줌
	DisconnectWithLayer();

	// 바꿀 레이어 인덱스에 this를 추가해줌
	CUR_LEVEL->AddObject(this, _LayerIdx, false);

	return;
}
