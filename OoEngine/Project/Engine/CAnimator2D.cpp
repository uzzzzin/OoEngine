#include "pch.h"
#include "CAnimator2D.h"

#include "CAnim.h"

CAnimator2D::CAnimator2D()
	: CComponent(COMPONENT_TYPE::ANIMATOR2D)
	, m_bRepeat(true)
	, m_CurAnim(nullptr)
{
}

CAnimator2D::CAnimator2D(const CAnimator2D& _Other)
	: CComponent(_Other)
	, m_CurAnim(nullptr)
	, m_bRepeat(_Other.m_bRepeat)
{
	for (const auto& pair : _Other.m_mapAnim)
	{
		CAnim* pCloneAnim = pair.second->Clone();
		pCloneAnim->setAnimator(this);
		m_mapAnim.insert(make_pair(pair.first, pCloneAnim));
	}

	if (nullptr != _Other.m_CurAnim)
	{
		m_CurAnim = FindAnim(_Other.m_CurAnim->GetName());
	}
}

CAnimator2D::~CAnimator2D()
{
	Delete_Map(m_mapAnim);
}


void CAnimator2D::finaltick()
{
	if (nullptr == m_CurAnim)
		return;

	if ((true == m_bRepeat) && true == m_CurAnim->IsFinish())
	{
		m_CurAnim->Reset();
	}

	m_CurAnim->finaltick();
}

void CAnimator2D::UpdateData()
{
	if (nullptr == m_CurAnim)
		return;

	m_CurAnim->UpdateData();
}

void CAnimator2D::SaveToFile(FILE* _File)
{
}

void CAnimator2D::LoadFromFile(FILE* _File)
{
}

void CAnimator2D::Clear()
{
	CAnim::Clear();
}

void CAnimator2D::Play(const wstring& _strAnimName, bool _repeat)
{
	CAnim* pAnim = FindAnim(_strAnimName);

	if (nullptr == pAnim)
		return;

	m_CurAnim = pAnim;
	m_bRepeat = _repeat;
	m_CurAnim->Reset();
}

void CAnimator2D::Create(const wstring& _strKey, Ptr<CTexture> _AtlasTex, Vec2 _vSliceSize, Vec2 _LeftTop, Vec2 _OffsetSize, int _FrmCount, float _FPS)
{
	CAnim* pAnim = FindAnim(_strKey);
	assert(!pAnim);

	pAnim = new CAnim;
	pAnim->Create(this, _AtlasTex, _vSliceSize, _LeftTop, _OffsetSize, _FrmCount, _FPS);
	m_mapAnim.insert(make_pair(_strKey, pAnim));
}

CAnim* CAnimator2D::FindAnim(const wstring& _strKey)
{
	map<wstring, CAnim*>::iterator iter = m_mapAnim.find(_strKey);

	if (iter == m_mapAnim.end())
		return nullptr;

	return iter->second;
}