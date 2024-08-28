#pragma once

class CCollider2D;

union CollisionID
{
	struct
	{
		UINT LeftID;
		UINT RightID;
	};

	UINT_PTR id;
};

class CCollisionMgr
	: public CSingleton<CCollisionMgr>
{
	SINGLETON(CCollisionMgr)

public:
	void tick();

private:
	UINT					m_LayerMatrix[LAYER_MAX];
	map<UINT_PTR, bool>		m_mapPrevInfo;		// 이전 프레임에 두 충돌체의 충돌여부

private:
	void CollisionBtwLayer(UINT _left, UINT _right);
	bool CollisionBtwCollider(CCollider2D* _pLeft, CCollider2D* _pRight);

public:
	void LayerCollisionActive(UINT _left, UINT _right);
	void LayerCollisionActive(const wstring& _LeftLayer, const wstring& _RightLayer);

	void Clear()
	{
		for (int i = 0; i < LAYER_MAX; ++i)
		{
			m_LayerMatrix[i] = 0;
		}
	}
};

