#include "pch.h"
#include "CTaskMgr.h"

#include "CAssetMgr.h"
#include "CLevelMgr.h"
#include "CRenderMgr.h"
#include "CLevel.h"
#include "CGameObject.h"
#include "CCollider2D.h"
#include "CStateMachine.h"
#include "CState.h"

CTaskMgr::CTaskMgr()
	: m_ObjectEvent(false)
{

}

CTaskMgr::~CTaskMgr()
{

}

void CTaskMgr::tick()
{
	ClearEvent();

	for (size_t i = 0; i < m_vecTask.size(); ++i)
	{
		switch (m_vecTask[i].Type)
		{
			case TASK_TYPE::SPAWN_OBJECT:
			{
				int LayerNum = (int)m_vecTask[i].Param_1;
				CGameObject* pGO = (CGameObject*)m_vecTask[i].Param_2;

				CLevel* pCurLevel = CUR_LEVEL;
				pCurLevel->AddObject(pGO, LayerNum, true);

				// 레벨 시작할 떄 부터 들어있는 GO가 아니기 떄문에
				// 스폰될 때 직접 begin()을 호출해주어야 한다.
				if(LEVEL_STATE::PLAY == pCurLevel->GetState())
					pGO->begin();

				m_ObjectEvent = true;
			}
			break;
			case TASK_TYPE::DELETE_OBJECT:
			{
				// 현재 -> Object Delete Task 추가  
				// 다음 프레임 -> Dead된 Object로 변경
				// 그 다음 프레임 -> 메모리에서 진짜 Delete
				CGameObject* pDeadObj = (CGameObject*)m_vecTask[i].Param_1;

				if (false == pDeadObj->IsDead()) // 이미 Dead되었는데, 또 Dead가 들어오면 다다음 프레임에서 이미 지워진 걸 지우려고 할 것을 막음.
				{
					list<CGameObject*> queue;
					queue.push_back(pDeadObj);

					// 레이어에 입력되는 오브젝트 포함, 그 밑에 달린 자식들까지 모두 확인
					while (!queue.empty())
					{
						CGameObject* pObject = queue.front();
						queue.pop_front();

						pObject->m_bDead = true;

						for (size_t i = 0; i < pObject->m_vecChild.size(); ++i)
						{
							queue.push_back(pObject->m_vecChild[i]);
						}
					}

					m_ObjectEvent = true;
				}
			}
			break;

			case TASK_TYPE::COLLIDER2D_WILL_DEACTIVE:
			{
				CCollider2D* pCollider = (CCollider2D*)m_vecTask[i].Param_1;
				pCollider->m_bWillDeactive = true; // 비활성화 될 예정이에요
			}
			break;

			case TASK_TYPE::COLLIDER2D_DEACTIVE:
			{
				CCollider2D* pCollider = (CCollider2D*)m_vecTask[i].Param_1;
				pCollider->m_bWillDeactive = false; // 비활성화 돨 예정은 아닌데요
				pCollider->m_bActive = false; // 아예 비활성화
			}
			break;

			case TASK_TYPE::LEVEL_CHANGE:
			{
				CLevel* pNextLevel = (CLevel*)m_vecTask[i].Param_1;
				LEVEL_STATE pNextState = (LEVEL_STATE)m_vecTask[i].Param_2;

				CRenderMgr::GetInst()->ClearRegisterCamera();
				CLevelMgr::GetInst()->ChangeLevel(pNextLevel);
				pNextLevel->ChangeState(pNextState);

				m_ObjectEvent = true;
			}
			break;

			case TASK_TYPE::LEVEL_STATE_CHANGE:
			{
				LEVEL_STATE pNextState = (LEVEL_STATE)m_vecTask[i].Param_1;
				CUR_LEVEL->ChangeState(pNextState);
			}
			break;

			case TASK_TYPE::ADD_CHILD:
			{

			}
			break;

			case TASK_TYPE::DISCONNECT_PARENT:
			{

			}
			break;

			case TASK_TYPE::DELETE_ASSET:
			{
				CAsset* pAsset = (CAsset*)m_vecTask[i].Param_1;
				int refCount = pAsset->GetRefCount();

				if (refCount > 1)
				{
					// Ref Count가 1보다 큰 상황이라면, AssetMgr외에 다른 곳에서 참조하고 있다는 것임.
					// AssetMgr의 참조를 끊음 --> 다른 곳에서 참조가 해제되면 Ref가 0이 되어 알아서 삭제됨.
					wstring msg = pAsset->GetKey() + L" : 애셋이 AssetMgr외에 다른 곳에서 참조하고 있습니다.AssetMgr 참조를 해제하시겠습니까?\r\n\n(AssetMgr 참조를 해제한다면 다른 곳에서의 참조가 해제되면 알아서 삭제됩니다.)";
					int id = MessageBox(nullptr, msg.c_str(), L"Asset Release Warning!",  MB_YESNO);
					
					if (IDCANCEL == id)
						break;
				}

				// AssetMgr의 참조를 끊어버리겠어요. (AssetMgr의 관리 포기)
				CAssetMgr::GetInst()->ReleaseAsset(pAsset->GetType(), pAsset->GetKey());
			}
			break;

			case TASK_TYPE::CHANGE_STATE:
			{
				CGameObject* pObj = (CGameObject*)m_vecTask[i].Param_1;
				CState* pNextState = (CState*)m_vecTask[i].Param_2;
				pObj->StateMachine()->GetDynamicFSM()->ChangeState_proc(pNextState);

				break;
			}
		}
	}
	m_vecTask.clear();
}
