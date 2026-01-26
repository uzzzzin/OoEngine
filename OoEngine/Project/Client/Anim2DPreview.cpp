#include "pch.h"
#include "Anim2DPreview.h"

#include <Engine/CTimeMgr.h>
#include <Engine/CAnim.h>

#include "Anim2DEditor.h"
#include "Anim2DTimeline.h"
#include "Anim2DAtlasBrowser.h"

Anim2DPreview::Anim2DPreview()
	: Anim2DEditorPanel("Preview", "##Anim2DPreview")
	, m_curPlayFrameCount(0)
	, m_bSizeMode(false)
	, m_accTime(0.f)
	, m_bFinish(false)
	, m_bRepeat(true)
	, m_ZoomScale(1.f)
	, m_bNoAnimKeyMsg(false)
{
	m_State[PLAY] = false;
	m_State[PAUSE] = false;
	m_State[STOP] = true;
}

Anim2DPreview::~Anim2DPreview()
{
}

void Anim2DPreview::render_tick()
{
	//assert(nullptr != GetTarget());	
	
	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());

	// ======================================================================================
	//! 1. Anim Key, Anim Realllll 생성
	//- Anim Key 입력
	//- 진짜 Anim 생성 버튼 및 로직 구현
	
	//! 2. Option 영역
	//- PLAY,PAUSE / STOP 옵션
	//- 실제 게임에 렌더되는 원본 크기로 보기 옵션
	//- Repeat 옵션
	//- Prev/Next Frame 옵션
	//- 현재 Frame 영역에 띄워진 프레임의 번호 (ex : 3 / 12)

	//! 3. Anim Frame 영역
	//- Duration 만큼 애님 보여주기
	// ======================================================================================

	float contentWidth = ImGui::GetWindowContentRegionMax().x - ImGui::GetWindowContentRegionMin().x;
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 1.85f);
	
	//! 1. Anim 생성 영역
	ImGui::Text("Anim Key");
	strncpy_s(m_NewAnimKey, GetOwnerEditor()->GetAnimKey(), sizeof(m_NewAnimKey) - 1);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(230);
	if (ImGui::InputTextWithHint("##NewAnimKey", u8"Key 미입력 시, Anim이 생성되지 않음.", m_NewAnimKey, IM_ARRAYSIZE(m_NewAnimKey)))
	{
		m_bNoAnimKeyMsg = false; // 입력이 있으니 메시지를 안 띄워도 됩니다
		GetOwnerEditor()->SetAnimKey(m_NewAnimKey);
	}

	if (true == m_bNoAnimKeyMsg)
	{
		ImGui::SameLine();
		//ImGui::SetCursorPosX(contentWidth * 0.7);
		ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 80, 80, 255));
		ImGui::Text(u8"Anim Key를 지정 안 하셨는데요?");
		ImGui::PopStyleColor();
	}

	ImGui::SameLine();
	ImGui::SetCursorPosX(contentWidth * 0.9);
	if (ImGui::Button(u8"Anim 추가##PreviewAddAnim")) 
	{
		if( '\0' == m_NewAnimKey[0]) // AnimKey가 비어있으면 Anim 만들면 안 됩니다
			m_bNoAnimKeyMsg = true;
		else
			AnimCreate();
	}


	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();

	// ======================================================================================	
	//! 2. Option 영역
	
	ImGui::SetCursorPosX(contentWidth * 0.025);
	if (ImGui::Button(u8"▶##PreviewPlay")) Play();
	ImGui::SameLine();
	if (ImGui::Button(u8"||##PreviewPause")) Pause();
	ImGui::SameLine();
	if (ImGui::Button(u8"■##PreviewStop")) Stop();
	ImGui::SameLine();

	ImGui::SetCursorPosX(contentWidth * 0.27);
	ImGui::Text(u8" Frame :");
	ImGui::SameLine();
	ImGui::TextColored(ImVec4(1.f, 0.85f, 0.2f, 1.f), "%zu", m_curPlayFrameCount);
	ImGui::SameLine();
	ImGui::Text(u8"/  %d", GetOwnerEditor()->GetVecAnimFrms().size()-1); // 0부터 시작
	ImGui::SameLine();
	if (ImGui::Button(u8"◀##PreviewPrevFrame")) PrevFrame();
	ImGui::SameLine();
	if (ImGui::Button(u8"▶##PreviewNextFrame")) NextFrame();
	ImGui::SameLine();

	ImGui::SetCursorPosX(contentWidth * 0.64);
	ImGui::Text("Size");
	ImGui::SameLine();

	if (ImGui::Button(m_bSizeMode ? "In Game" : "Free"))
		m_bSizeMode = !m_bSizeMode;
	ImGui::SameLine();


	ImGui::SetCursorPosX(contentWidth * 0.885);
	ImGui::Checkbox("Repeat", &m_bRepeat);

	ImGui::PopStyleVar(1);
	ImGui::Spacing();
	ImGui::Separator();
	
	// ======================================================================================
	//! 3. Anim Frame 영역
	Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();
	const vector<tAnimFrm>& pFrms = GetOwnerEditor()->GetVecAnimFrms();
	const vector<tTimelineRender>& pFrmRenders =GetOwnerEditor()->GetVecFrmRender();

	if (nullptr == pAtlasTex)
		return;
	
	if (0 == pFrms.size() || 0 == pFrmRenders.size())
		return;

	// PLAY 상태 ==========================================================================
	if (true == m_State[PLAY])
	{
		if (true == m_State[PAUSE] || true == m_State[STOP])
			assert(nullptr);

		if (true == m_bFinish  && true == m_bRepeat) // 애님 재생이 끝난 상태
		{
			m_bFinish = false; // 반복이 켜져있으면 다시 재생시켜줘야죠
		}

		if (false == m_bFinish) // 애님이 재생 되어야 하는 상태
		{
			m_accTime += ENGINE_DT;

			// Play 누적 시간이 현재 프레임의 Duration보다 커졌다면
			if (m_accTime > pFrms[m_curPlayFrameCount].Duration)
			{
				m_accTime = m_accTime - pFrms[m_curPlayFrameCount].Duration; // 오버된 시간은 그만큼 누적에서 차감

				++m_curPlayFrameCount; // 다음 프레임으로 넘김

				// 현재 프레임이 마지막 프레임이 되었다면 맨 처음 프레임으로
				if (m_curPlayFrameCount >= pFrms.size())
				{
					//m_curPlayFrameCount = (int)pFrms.size() - 1;
					m_curPlayFrameCount = 0;
					m_bFinish = true; // 현 Anim 플레이 끝났어요
				}
				m_accTime = 0.f; // 누적 시간도 초기화
			}
		}
	}

	// PAUSE 상태  ==========================================================================
	//else if (true == m_State[PAUSE])
	//{
	//	if (true == m_State[PLAY] || true == m_State[STOP])
	//		assert(nullptr);
	//}

	// STOP 상태  ==========================================================================
	//else if (true == m_State[STOP])
	//{
	//	if (true == m_State[PLAY] || true == m_State[PAUSE])
	//		assert(nullptr);
	//}


	// 마우스 휠로 Anim Frame 확대/축소 하기
	if (0.f < ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) // == KEY_PRESSED(KEY::LCTRL)
	{
		m_ZoomScale += 0.05f;

		// 최대 5배 줌 가능
		if (5.f < m_ZoomScale)
			m_ZoomScale = 5.f;
	}
	else if (0.f > ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
	{
		m_ZoomScale -= 0.05f;

		if (0.2 > m_ZoomScale)
			m_ZoomScale = 0.5f;
	}

	// Anim Frame 사이즈 조절 옵션
	if (true == m_bSizeMode)
	{
		// 인게임 실제 크기
		ImGui::Image(pAtlasTex->GetSRV().Get(), ImVec2(pFrms[m_curPlayFrameCount].vSliceSize.x, pFrms[m_curPlayFrameCount].vSliceSize.y), pFrmRenders[m_curPlayFrameCount].pUVLeftTop, pFrmRenders[m_curPlayFrameCount].pUVDownRight);
	}
	else
	{
		ImVec2 renderSize = pFrmRenders[m_curPlayFrameCount].FrameRenderSize;
		renderSize = ImVec2(renderSize.x * m_ZoomScale, renderSize.y * m_ZoomScale);

		// 최적 크기
		ImGui::Image(pAtlasTex->GetSRV().Get(), renderSize, pFrmRenders[m_curPlayFrameCount].pUVLeftTop, pFrmRenders[m_curPlayFrameCount].pUVDownRight);
		//ImGui::Image(pAtlasTex->GetSRV().Get(), pFrmRenders[m_curPlayFrameCount].FrameRenderSize, pFrmRenders[m_curPlayFrameCount].pUVLeftTop, pFrmRenders[m_curPlayFrameCount].pUVDownRight);
	}

	// 방금 그려진 Image 영역
	ImVec2 min = ImGui::GetItemRectMin();
	ImVec2 max = ImGui::GetItemRectMax();

	// 테두리 그리기
	ImGui::GetWindowDrawList()->AddRect(min, max, IM_COL32(255, 255, 255, 255), 0.0f, 0, 1.0f);
}

void Anim2DPreview::DeActivate()
{
	Stop();
	
	m_accTime = 0.f;
	m_ZoomScale = 1.f;
	m_bFinish = false;
	m_curPlayFrameCount = 0;
}

void Anim2DPreview::Play()
{
	m_State[STOP] = false;
	m_State[PAUSE] = false;
	m_State[PLAY] = true;
}

void Anim2DPreview::Pause()
{
	m_State[PLAY] = false;
	m_State[STOP] = false;
	m_State[PAUSE] = true;
}

void Anim2DPreview::Stop()
{
	m_State[PLAY] = false;
	m_State[PAUSE] = false;
	m_State[STOP] = true;

	m_curPlayFrameCount = 0;
}

void Anim2DPreview::PrevFrame()
{
	if(0 != m_curPlayFrameCount)
		m_curPlayFrameCount += -1;
}

void Anim2DPreview::NextFrame()
{
	if (m_curPlayFrameCount < GetOwnerEditor()->GetVecAnimFrms().size() - 1)
		m_curPlayFrameCount += 1;
	else
		m_curPlayFrameCount = 0;
}

void Anim2DPreview::AnimCreate()
{
	Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();
	vector<tAnimFrm> pVecAnimFrms = GetOwnerEditor()->GetVecAnimFrms();

	if (nullptr == pAtlasTex || 0 == pVecAnimFrms.size())
	{
		// 뭔가 안 만들어짐 표시를 보여주면 좋을 것 같은데용
		return;
	}

	if (strcmp(GetOwnerEditor()->GetAnimKey(), m_NewAnimKey) != 0)
	{
		assert(nullptr);
	}

	wstring animKey = path(GetOwnerEditor()->GetAnimKey()).wstring();

	//! New Anim 생성인 상태
	if (ANIM2D_NEW == GetOwnerEditor()->GetMode())
	{
		Stop();
		GetTarget()->Animator2D()->Create(animKey, pAtlasTex, pVecAnimFrms);
		GetOwnerEditor()->SetActive(false);
		return;
	}

	//! 기존 Anim 편집 상태
	if (ANIM2D_EDIT == GetOwnerEditor()->GetMode())
	{
		CAnim* pCurAnim = GetTarget()->Animator2D()->FindAnim(animKey);
		pCurAnim->SetAnimData(pVecAnimFrms, pAtlasTex);
		GetOwnerEditor()->SetActive(false);
		return;
	}
}

void Anim2DPreview::LoadAnimFrmData()
{
}