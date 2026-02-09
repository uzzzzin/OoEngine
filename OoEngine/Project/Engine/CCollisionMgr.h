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
	UINT					m_LayerMatrix[LAYER_MAX]; // 32 * 32
	map<UINT_PTR, bool>		m_mapPrevInfo;			  // 이전 프레임에 두 충돌체의 충돌여부

	bool                    m_debugOption;

private:
	void CollisionBtwLayer(UINT _left, UINT _right);
	bool CollisionBtwCollider(CCollider2D* _pLeft, CCollider2D* _pRight);

public:
	const UINT* GetLayerMatrix() { return m_LayerMatrix;}

	void SetDebugOption(bool _OnOff) { m_debugOption = _OnOff; }
	bool IsDebugOption() { return m_debugOption; }

public:
	void LayerCollisionActiveToggle(UINT _left, UINT _right); // Matrix에서 Layer끼리 Collison 할건지 껐켜하는 함수
	void LayerCollisionActiveToggle(const wstring& _LeftLayer, const wstring& _RightLayer);

	void Clear()
	{
		for (int i = 0; i < LAYER_MAX; ++i)
		{
			m_LayerMatrix[i] = 0;
		}
	}

public:
	void SaveToFile(FILE* _File);
	void LoadFromFile(FILE* _File);
};

