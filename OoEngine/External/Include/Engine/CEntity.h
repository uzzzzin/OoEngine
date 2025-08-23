#pragma once

class CEntity
{
private:
	static UINT g_NextID;

private:
	const UINT	m_ID;
	wstring		m_Name;

public:
	void SetName(const wstring& _strName) { m_Name = _strName; }
	const wstring& GetName() { return m_Name; }
	UINT GetID() { return m_ID; }

	// 자기 자신을 반환
	virtual CEntity* Clone() = 0;

public:
	CEntity();
	CEntity(const CEntity& _Origin);
	virtual ~CEntity();
};