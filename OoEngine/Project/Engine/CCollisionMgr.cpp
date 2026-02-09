#include "pch.h"
#include "CCollisionMgr.h"

#include "CLevelMgr.h"
#include "CLevel.h"
#include "CLayer.h"

#include "CGameObject.h"
#include "CCollider2D.h"

CCollisionMgr::CCollisionMgr()
	: m_LayerMatrix{}
	, m_debugOption(true)
{

}

CCollisionMgr::~CCollisionMgr()
{

}

void CCollisionMgr::tick()
{
	if (nullptr == CLevelMgr::GetInst()->GetCurLevel())
		return;

	//		col
	// 32 ㅡㅡㅡ 0
	// ㅡㅡㅡㅡㅡㅡㅡ
	// row		 /
	//	0	   /
	//	|    /
	//	|  /
	//	|/
	//  32	

	for (UINT iRow = 0; iRow < LAYER_MAX; ++iRow)
	{
		for (UINT iCol = iRow; iCol < LAYER_MAX; ++iCol)
		{
			if (!(m_LayerMatrix[iRow] & (1 << iCol)))
				continue;

			// iRow 레이어 <-> iCol 레이어의 충돌검사 진행.
			CollisionBtwLayer(iRow, iCol);
		}
	}
}

void CCollisionMgr::CollisionBtwLayer(UINT _left, UINT _right)
{
	CLevel* pCurLevel = CUR_LEVEL;

	CLayer* pLeftLayer = pCurLevel->GetLayer(_left);
	CLayer* pRightLayer = pCurLevel->GetLayer(_right);

	const vector<CGameObject*>& vecLeft = pLeftLayer->GetLayerObjects();
	const vector<CGameObject*>& vecRight = pRightLayer->GetLayerObjects();

	for (size_t i = 0; i < vecLeft.size(); ++i)
	{
		// 충돌체가 없는 경우
		if (nullptr == vecLeft[i]->Collider2D())
			continue;

		size_t j = 0;
		if (_left == _right) // Left, Right 동일 레이어인 경우, 이중 검사를 피하기 위함
		{
			j = i + 1;
		}

		for (; j < vecRight.size(); ++j)
		{
			// 충돌체를 보유하고 있지 않거나, 충돌을 진행시킬 두 대상이 동일한 오브젝트인 경우
			if (nullptr == vecRight[j]->Collider2D())// || vecLeft[i] == vecRight[j] )
				continue;

			// 두 충돌체의 아이디를 조합
			CollisionID ID = {};
			ID.LeftID = vecLeft[i]->Collider2D()->GetID();
			ID.RightID = vecRight[j]->Collider2D()->GetID();

			// 이전 프레임 충돌 확인
			map<UINT_PTR, bool>::iterator iter = m_mapPrevInfo.find(ID.id);
			if (iter == m_mapPrevInfo.end())
			{
				m_mapPrevInfo.insert(make_pair(ID.id, false));
				iter = m_mapPrevInfo.find(ID.id);
			}

			bool bDead = vecLeft[i]->IsDead() || vecRight[j]->IsDead();

			bool bActive = vecLeft[i]->Collider2D()->IsActive() && vecRight[j]->Collider2D()->IsActive();
			bool bWillDeactive = vecLeft[i]->Collider2D()->IsWillDeactive() || vecRight[j]->Collider2D()->IsWillDeactive();
			// bWillDeactive --> 둘 중 하나라도 충돌체가 비활성화 될 예정이면 true, 둘 다 충돌체 비활성화 예정이 아니라면 false

			if (false == bActive) // 둘 중 하나라도 비활성화 되어있으면 충돌 체크를 진행하지 않는다.
				continue;

			// 지금 겹쳐있다.
			if (CollisionBtwCollider(vecLeft[i]->Collider2D(), vecRight[j]->Collider2D()))
			{
				// 이전에도 겹쳐있었다.
				if (true == iter->second)
				{	
					// 둘 중 하나라도 (죽을 예정 or 비활성화 될 예정)
					if ((true == bDead) || (true == bWillDeactive))
					{
						vecLeft[i]->Collider2D()->EndOverlap(vecRight[j]->Collider2D());
						vecRight[j]->Collider2D()->EndOverlap(vecLeft[i]->Collider2D());
						iter->second = false;
					}
					else
					{
						vecLeft[i]->Collider2D()->Overlap(vecRight[j]->Collider2D());
						vecRight[j]->Collider2D()->Overlap(vecLeft[i]->Collider2D());
					}
				}
				// 이전에 충돌한 적이 없다.  이번 프레임에 충돌 시작
				else
				{
					// 둘 다 Dead상태가 아니고, 비활성화 될 예정도 아닌데 첫 충돌 --> BeginOverlap
					if ((false == bDead) && (false == bWillDeactive))
					{
						vecLeft[i]->Collider2D()->BeginOverlap(vecRight[j]->Collider2D());
						vecRight[j]->Collider2D()->BeginOverlap(vecLeft[i]->Collider2D());
						iter->second = true;
					}
					// else
					// 둘 중 하나라도 Dead 상태면, 충돌을 없었던 것으로 한다.
					// 둘 중 하나라도 비활성화 될 예정이라면, 충돌을 없었던 것으로 한다.
				}
			}

			// 지금 떨어져 있다.
			else
			{
				// 이전에는 겹쳐있었다.
				if (iter->second)
				{
					vecLeft[i]->Collider2D()->EndOverlap(vecRight[j]->Collider2D());
					vecRight[j]->Collider2D()->EndOverlap(vecLeft[i]->Collider2D());
					iter->second = false;
				}
			}
		}
	}
}

bool CCollisionMgr::CollisionBtwCollider(CCollider2D* _pLeft, CCollider2D* _pRight)
{
	const Matrix& matLeft = _pLeft->GetColliderWorldMat();
	const Matrix& matRight = _pRight->GetColliderWorldMat();

	// Rect Local
	// 0 -- 1
	// |    |
	// 3 -- 2
	static Vec3 arrRect[4] = { Vec3(-0.5f, 0.5f, 0.f)
							  , Vec3(0.5f, 0.5f, 0.f)
							  , Vec3(0.5f, -0.5f, 0.f)
							  , Vec3(-0.5f, -0.5f, 0.f) };

	Vec3 arrProj[4] = {}; // 투영축이 되면서도, 다른 투영축에 투영이 되기도 할

	arrProj[0] = XMVector3TransformCoord(arrRect[1], matLeft) - XMVector3TransformCoord(arrRect[0], matLeft);
	arrProj[1] = XMVector3TransformCoord(arrRect[3], matLeft) - XMVector3TransformCoord(arrRect[0], matLeft);

	arrProj[2] = XMVector3TransformCoord(arrRect[1], matRight) - XMVector3TransformCoord(arrRect[0], matRight);
	arrProj[3] = XMVector3TransformCoord(arrRect[3], matRight) - XMVector3TransformCoord(arrRect[0], matRight);

	Vec3 vCenter = XMVector3TransformCoord(Vec3(0.f, 0.f, 0.f), matRight) - XMVector3TransformCoord(Vec3(0.f, 0.f, 0.f), matLeft);

	// i 번째 투영축으로 4개의 표면벡터를 투영시킨다.
	for (int i = 0; i < 4; ++i)
	{
		// i 번째 표면백터를 투영축으로 삼는다
		Vec3 vAxis = arrProj[i];

		// 단위벡터로 만들어서 내적할 경우 투영된 길이를 구할 수 있게 한다.
		vAxis.Normalize(); // 현재 투영 기준축은 Normalize

		// 축 방향으로 얼마나 퍼져있는지.. 
		// 투영축에 도형들의 표면 벡터가 투영된 길이를 누적시킬 변수
		float ProjAcc = 0.f;

		// 반복문 돌면서 4개의 표면벡터를 지정된 투영축으로 투영시켜서 길이를 누적받는다.
		for (int j = 0; j < 4; ++j)
		{
			ProjAcc += abs(vAxis.Dot(arrProj[j]));
		}

		// 도형의 중심과 중심은 절반을 기준으로 하기 떄문에 투영된 길이의 합도 절반으로 나눈다.
		ProjAcc /= 2.f;

		// 두 충돌체의 중심을 이은 벡터도 투영시킨다.
		float fCenterDist = abs(vAxis.Dot(vCenter));

		// 중심을 이은 벡터를 투영시킨 길이가, 표면을 투영시킨 길이의 절반보다 크다면 
		// 둘을 분리시킬 수 있다. --> 분리축이 있다. --> 충돌 X
		if (ProjAcc < fCenterDist)
		{
			return false;
		}
	}

	// 4번의 테스트동안 분리할 수 없었다. (분리축이 없었다)
	return true;
}

void CCollisionMgr::LayerCollisionActiveToggle(UINT _left, UINT _right)
{
	UINT iRow = (UINT)_left;
	UINT iCol = (UINT)_right;

	// 무조건 Row가 Col보다 작도록
	if (iRow > iCol)
	{
		iRow = _right;
		iCol = _left;
	}

	UINT CheckBit = (1 << iCol);

	if (m_LayerMatrix[iRow] & CheckBit) // 이미 켜져있으면
	{
		m_LayerMatrix[iRow] &= ~CheckBit; // 꺼요
	}
	else // 꺼져 있으면
	{
		m_LayerMatrix[iRow] |= CheckBit; // 켜요
	}
}

void CCollisionMgr::LayerCollisionActiveToggle(const wstring& _LeftLayer, const wstring& _RightLayer)
{
	CLevel* pCurLevel = CUR_LEVEL;

	CLayer* pLeftLayer = pCurLevel->GetLayer(_LeftLayer);
	CLayer* pRightLayer = pCurLevel->GetLayer(_RightLayer);

	// 이름에 해당하는 Layer 가 존재하지 않으면
	assert(pLeftLayer && pRightLayer);

	LayerCollisionActiveToggle(pLeftLayer->GetLayerNum(), pRightLayer->GetLayerNum());
}

void CCollisionMgr::SaveToFile(FILE* _File)
{
	fwrite(m_LayerMatrix, sizeof(UINT), LAYER_MAX, _File);
}

void CCollisionMgr::LoadFromFile(FILE* _File)
{
	fread(m_LayerMatrix, sizeof(UINT), LAYER_MAX, _File);
}