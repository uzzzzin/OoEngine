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

CAnim::~CAnim()
{
}

void CAnim::finaltick()
{
	m_AccTime += DT;

	// 현재 프레임의 정해진 시간보다 더 진행되었다면
	if (m_vecFrm[m_CurFrmIdx].Duration < m_AccTime)
	{
		++m_CurFrmIdx; // 다음 프레임으로 넘김

		// 마지막 프레임이면 맨 처음 프레임으로
		if (m_vecFrm.size() <= m_CurFrmIdx)
		{
			m_CurFrmIdx = 0;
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

	tAnimData2D data = {};
	data.UseAnim2D = 0; // 애니메이션을 사용하지 않는 중입니다

	pCB->SetData(&data);
	pCB->UpdateData(); // CB비우고 B2 레지스터 바인딩.
}

void CAnim::Create(CAnimator2D* _Animator, Ptr<CTexture> _Atlas,Vec2 _vSliceSize, Vec2 _vLeftTop, Vec2 _vOffset, int _FrmCount, float _FPS)
{
	m_Animator = _Animator;
	m_AtlasTex = _Atlas;

	int frameXCount = _Atlas->GetWidth() / _vSliceSize.x;
	int frameYCount = _Atlas->GetHeight() / _vSliceSize.y;

	for (int i = 0; i < _FrmCount; ++i)
	{
		tAnimFrm frm = {};
		//! 추후 imgui 넣으면서 코드 변경
		//? uv 기준으로 정규화까지 진행한 코드임. 자꾸 헷갈리더라
		frm.vSliceSize = Vec2(_vSliceSize.x / _Atlas->GetWidth(),_vSliceSize.y / _Atlas->GetHeight());

		float pX = _vLeftTop.x + (_vSliceSize.x * (i % frameXCount));
		float pY = _vLeftTop.y + (_vSliceSize.y * (i / frameXCount));

		frm.vLeftTop = Vec2(pX / _Atlas->GetWidth(), pY / _Atlas->GetHeight());

		frm.vOffset = Vec2(_vOffset.x / (float)_Atlas->GetWidth(), _vOffset.y / (float)_Atlas->GetHeight());

		frm.Duration = 1.f / _FPS;

		m_vecFrm.push_back(frm);
	}
}