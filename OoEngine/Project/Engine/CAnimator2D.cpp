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
	pAnim->SetName(_strKey);
	pAnim->Create(this, _AtlasTex, _vSliceSize, _LeftTop, _OffsetSize, _FrmCount, _FPS);
	m_mapAnim.insert(make_pair(_strKey, pAnim));
}

void CAnimator2D::Create(const wstring& _strKey, Ptr<CTexture> _AtlasTex, const vector<tAnimFrm>& _vecFrm)
{
	CAnim* pAnim = FindAnim(_strKey);
	assert(!pAnim);

	pAnim = new CAnim;
	pAnim->SetName(_strKey);
	pAnim->Create(this, _AtlasTex, _vecFrm);
	m_mapAnim.insert(make_pair(_strKey, pAnim));
}


void CAnimator2D::Delete(const wstring& _strKey)
{
	CAnim* pDeleteAnim = FindAnim(_strKey);

	// 삭제하려는 Anim이 현재 플레이중인 Anim이라면
	if (m_CurAnim == pDeleteAnim)
	{
		m_CurAnim->m_bFinish = true;
		m_CurAnim = nullptr;
	}

	m_mapAnim.erase(_strKey);
	delete pDeleteAnim;
}

CAnim* CAnimator2D::FindAnim(const wstring& _strKey)
{
	map<wstring, CAnim*>::iterator iter = m_mapAnim.find(_strKey);

	if (iter == m_mapAnim.end())
		return nullptr;

	return iter->second;
}

const wstring& CAnimator2D::FindAnimKey(CAnim* _anim)
{
	for (const auto& [pKey, pAnim] : m_mapAnim)
	{
		if (_anim == pAnim)
		{
			return pKey; // 찾으면 해당 키 반환
		}
	}

	return wstring();
}

void CAnimator2D::SaveToFile(FILE* _File)
{
	// 1. 애니메이션 개수 저장
	size_t AnimCount = m_mapAnim.size();
	fwrite(&AnimCount, sizeof(size_t), 1, _File);

	// 2. 애님 저장
	for (const auto& pair : m_mapAnim)
	{
		pair.second->SaveToFile(_File);
	}

	// 3. 플레이 중이던 애니메이션의 키 저장
	wstring PlayAnimName;
	if (nullptr != m_CurAnim)
	{
		PlayAnimName = m_CurAnim->GetName();
	}
	SaveWString(PlayAnimName, _File);

	// 4. 반복 상태 저장
	fwrite(&m_bRepeat, sizeof(bool), 1, _File);
}

void CAnimator2D::LoadFromFile(FILE* _File)
{
	// 1. 애니메이션 개수 로드
	size_t AnimCount = 0;
	fread(&AnimCount, sizeof(size_t), 1, _File);

	// 2. 애님 로드
	for (size_t i = 0; i < AnimCount; ++i)
	{
		CAnim* pAnim = new CAnim;
		pAnim->LoadFromFile(_File);

		//pAnim->m_Animator = this;
		pAnim->setAnimator(this);
		m_mapAnim.insert(make_pair(pAnim->GetName(), pAnim));
	}

	// 3. 플레이 중이던 애니메이션의 키 로드
	wstring PlayAnimName;
	LoadWString(PlayAnimName, _File);

	if (!PlayAnimName.empty())
	{
		m_CurAnim = FindAnim(PlayAnimName);
	}

	// 4. 반복 상태 로드
	fread(&m_bRepeat, sizeof(bool), 1, _File);
}