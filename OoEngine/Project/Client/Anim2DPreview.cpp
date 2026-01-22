#include "pch.h"
#include "Anim2DPreview.h"
#include <Anim2DTimeline.h>

Anim2DPreview::Anim2DPreview()
	: Anim2DEditorPanel("Preview", "##Anim2DPreview")
	, m_curPlayFrameCount(0)
	, m_bSizeMode(false)
{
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
	static char buff[256] = "";
	ImGui::Text("Anim Key");
	ImGui::SameLine();
	ImGui::SetNextItemWidth(230);
	ImGui::InputTextWithHint("##NewAnimKey", u8"Key 미입력 시, Anim이 생성되지 않음.", buff, IM_ARRAYSIZE(buff));
	ImGui::SameLine();

	ImGui::SetCursorPosX(contentWidth * 0.9);
	if (ImGui::Button(u8"Anim 추가##PreviewAddAnim")) AnimCreate();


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
	ImGui::Text(u8"/  12"); //추후에 총 프레임 개수로 값 변경 예정
	ImGui::SameLine();
	if (ImGui::Button(u8"◀##PreviewPrevFrame")) PrevFrame();
	ImGui::SameLine();
	if (ImGui::Button(u8"▶##PreviewNextFrame")) NextFrame();
	ImGui::SameLine();

	ImGui::SetCursorPosX(contentWidth * 0.64);
	ImGui::Text("Size");
	ImGui::SameLine();

	if (ImGui::Button(m_bSizeMode ? "Fit" : "In Game"))
		m_bSizeMode = !m_bSizeMode;
	ImGui::SameLine();


	ImGui::SetCursorPosX(contentWidth * 0.885);
	ImGui::Checkbox("Repeat", &m_bRepeat);

	ImGui::PopStyleVar(1);
	ImGui::Spacing();
	ImGui::Separator();
	
	// ======================================================================================
	//! 3. Anim Frame 영역
	
	// 텍스트 가이드라인 부분
	ImGui::Dummy(ImVec2(250.f, 250.f));
	//CImGuiMgr::GetInst()->FindEditorUI<Anim2DTimeline>("Timeline")->GetSliceSize();

	ImVec2 min = ImGui::GetItemRectMin();
	ImVec2 max = ImGui::GetItemRectMax();
	ImGui::GetWindowDrawList()->AddRect(min, max, IM_COL32(100, 100, 100, 180), 0.f, 0, 1.8f);
}

void Anim2DPreview::Play()
{
}

void Anim2DPreview::Pause()
{
}

void Anim2DPreview::Stop()
{
}

void Anim2DPreview::PrevFrame()
{
}

void Anim2DPreview::NextFrame()
{
}

void Anim2DPreview::RepeatCheck()
{
}

void Anim2DPreview::RenderSizeOption()
{
}

void Anim2DPreview::AnimCreate()
{
}
