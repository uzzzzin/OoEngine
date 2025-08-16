#include "pch.h"
#include "CGameObjectEx.h"

#include <Engine/CGC.h>
#include <Engine/CComponent.h>

void CGameObjectEx::finaltick()
{
	// Component finaltick 호출
	for (UINT i = 0; i < UINT(COMPONENT_TYPE::END); ++i)
	{
		if (nullptr != GetComponent(COMPONENT_TYPE(i)))
		{
			GetComponent(COMPONENT_TYPE(i))->finaltick();
		}
	}

	// 자식GO finaltick 호출
	vector<CGameObject*> vecChild = GetChildren();
	vector<CGameObject*>::iterator iter = vecChild.begin();
	for (; iter != vecChild.end();)
	{
		(*iter)->finaltick();

		if ((*iter)->IsDead())
		{
			CGC::GetInst()->Add(*iter);
			iter = vecChild.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}
