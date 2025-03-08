#pragma once

class CEntity
{
private:
	static UINT g_NextID;

private:
	const UINT	m_ID;
	wstring		m_strName;

public:
	void SetName(const wstring& _strName) { m_strName = _strName; }
	const wstring& GetName() { return m_strName; }
	UINT GetID() { return m_ID; }

	//TODO: 추상클래스로서 사용할 Entity에게 줄 순수가상함수 만들기
	//TODO: ex) Clone()
public:
	CEntity();
	CEntity(const CEntity& _Origin);
	virtual ~CEntity();
};