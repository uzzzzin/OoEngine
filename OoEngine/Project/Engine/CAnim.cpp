#include "pch.h"
#include "CAnim.h"

#include "CTimeMgr.h"
#include "CDevice.h"
#include "CConstBuffer.h"

CAnim::CAnim()
	: m_Animator(nullptr)
	, m_CurFrmIdx(0)
	, m_bFinish(false)
	, m_AccTime(0.f)
{
}

CAnim::CAnim(const CAnim& _Other)
	: CEntity(_Other)
	, m_Animator(nullptr)
	, m_vecFrm(_Other.m_vecFrm)
	, m_CurFrmIdx(_Other.m_CurFrmIdx)
	, m_bFinish(_Other.m_bFinish)
	, m_AtlasTex(_Other.m_AtlasTex)
	, m_AccTime(_Other.m_AccTime)
{
}

CAnim::~CAnim()
{
}

void CAnim::finaltick()
{
	if (true == m_bFinish)
		return;

	m_AccTime += DT;

	// 현재 프레임의 정해진 시간보다 더 진행되었다면
	if (m_vecFrm[m_CurFrmIdx].Duration < m_AccTime)
	{
		m_AccTime = m_AccTime - m_vecFrm[m_CurFrmIdx].Duration;

		++m_CurFrmIdx; // 다음 프레임으로 넘김

		// 마지막 프레임이면 맨 처음 프레임으로
		if (m_vecFrm.size() <= m_CurFrmIdx)
		{
			m_CurFrmIdx = (int)m_vecFrm.size()-1;
			m_bFinish = true; // 현Anim 끝났어요
		}
		m_AccTime = 0.f; // 누적 시간도 초기화
	}
}

void CAnim::UpdateData()
{
	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::ANIM2D_DATA);

	tAnimData2D data = {};
	data.vSlizeSize = m_vecFrm[m_CurFrmIdx].vSliceSize;
	data.vLeftTop = m_vecFrm[m_CurFrmIdx].vLeftTop;
	data.vOffset = m_vecFrm[m_CurFrmIdx].vOffset;
	data.UseAnim2D = 1; // 애니메이션을 사용중입니다

	pCB->SetData(&data);
	pCB->UpdateData(); // B2 레지스터 바인딩.

	m_AtlasTex->UpdateData(10); // 아틀라스 텍스쳐 T10 바인딩
}

void CAnim::Clear()
{
	static CConstBuffer* pCB = GET_CONSTBUFFER(CB_TYPE::ANIM2D_DATA);
	pCB->Clear();

	tAnimData2D data = {};
	//data.UseAnim2D = 0; // 애니메이션을 사용하지 않는 중입니다

	//pCB->SetData(&data);
	//pCB->UpdateData(); // CB비우고 B2 레지스터 바인딩.
}

void CAnim::Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas,Vec2 _vSliceSize, Vec2 _vLeftTop, Vec2 _vOffset, int _FrmCount, float _FPS)
{
	assert(_Atlas.Get());
	m_Animator = _Animator;
	m_AtlasTex = _Atlas;

	// Atlas texture에서 sliceSize에 의해 나올 수 있는 슬라이스 x,y 각각의 개수
	int frameXCount = int(_Atlas->GetWidth() / _vSliceSize.x);
	int frameYCount = int(_Atlas->GetHeight() / _vSliceSize.y);

	for (int i = 0; i < _FrmCount; ++i)
	{
		tAnimFrm frm = {};
		//TODO 추후 imgui 넣으면서 코드 변경 --> 특히 개별 프레임 offset 추가해야함
		//? uv 기준!!! 으로 정규화까지 진행한 코드임. 자꾸 헷갈리더라
		frm.vSliceSize = Vec2(_vSliceSize.x / _Atlas->GetWidth(),_vSliceSize.y / _Atlas->GetHeight());

		float pX = _vLeftTop.x + (_vSliceSize.x * (i % frameXCount));
		float pY = _vLeftTop.y + (_vSliceSize.y * (i / frameXCount));

		frm.vLeftTop = Vec2(pX / _Atlas->GetWidth(), pY / _Atlas->GetHeight());

		frm.vOffset = Vec2(_vOffset.x / (float)_Atlas->GetWidth(), _vOffset.y / (float)_Atlas->GetHeight());

		frm.Duration = 1.f / _FPS;

		m_vecFrm.push_back(frm);
	}
}

void CAnim::Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas, const vector<tAnimFrm>& _vecFrm)
{
	assert(_Atlas.Get());
	m_Animator = _Animator;
	m_AtlasTex = _Atlas;

	for (int i = 0; i < _vecFrm.size(); ++i)
	{
		tAnimFrm frm = {};
		frm.vSliceSize = Vec2(_vecFrm[i].vSliceSize.x / (float)_Atlas->GetWidth(), _vecFrm[i].vSliceSize.y / (float)_Atlas->GetHeight());
		frm.vLeftTop = Vec2(_vecFrm[i].vLeftTop.x / (float)_Atlas->GetWidth(), _vecFrm[i].vLeftTop.y / (float)_Atlas->GetHeight());
		frm.vOffset = Vec2(_vecFrm[i].vOffset.x / (float)_Atlas->GetWidth(), _vecFrm[i].vOffset.y / (float)_Atlas->GetHeight());
		frm.Duration = _vecFrm[i].Duration;
	
		m_vecFrm.push_back(frm);
	}
}

void CAnim::SetAnimData(vector<tAnimFrm> _vecFrm, Ptr<CTexture> _Atlas)
{
	assert(_Atlas.Get());
	m_vecFrm.clear();
	m_AtlasTex = _Atlas;

	for (int i = 0; i < _vecFrm.size(); ++i)
	{
		tAnimFrm frm = {};
		frm.vSliceSize = Vec2(_vecFrm[i].vSliceSize.x / (float)_Atlas->GetWidth(), _vecFrm[i].vSliceSize.y / (float)_Atlas->GetHeight());
		frm.vLeftTop = Vec2(_vecFrm[i].vLeftTop.x / (float)_Atlas->GetWidth(), _vecFrm[i].vLeftTop.y / (float)_Atlas->GetHeight());
		frm.vOffset = Vec2(_vecFrm[i].vOffset.x / (float)_Atlas->GetWidth(), _vecFrm[i].vOffset.y / (float)_Atlas->GetHeight());
		frm.Duration = _vecFrm[i].Duration;

		m_vecFrm.push_back(frm);
	}
}

void CAnim::SaveToFile(FILE* _File)
{
	// 1. Anim Name 저장
	SaveWString(GetName(), _File);

	// 2. 모든 프레임 정보 저장 (프레임 개수, 프레임 데이터)
	size_t FrmSize = m_vecFrm.size();
	fwrite(&FrmSize, sizeof(size_t), 1, _File);
	fwrite(m_vecFrm.data(), sizeof(tAnimFrm), m_vecFrm.size(), _File);

	// 3. 애니메이션이 참조하던 텍스쳐 정보 저장
	SaveAssetRef(m_AtlasTex, _File);
}

void CAnim::LoadFromFile(FILE* _File)
{
	// 1. Anim Name 로드
	wstring strName;
	LoadWString(strName, _File);
	SetName(strName);

	// 2. 모든 프레임 정보 로드 (프레임 개수, 프레임 데이터)
	size_t FrmSize = 0;
	fread(&FrmSize, sizeof(size_t), 1, _File);
	m_vecFrm.resize(FrmSize);
	fread(m_vecFrm.data(), sizeof(tAnimFrm), m_vecFrm.size(), _File);

	// 3. 애니메이션이 참조하던 텍스쳐 정보 로드
	LoadAssetRef(m_AtlasTex, _File);
}