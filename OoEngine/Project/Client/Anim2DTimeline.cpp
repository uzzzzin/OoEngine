#include "pch.h"
#include "Anim2DTimeline.h"

#include "Anim2DAtlasBrowser.h"

Anim2DTimeline::Anim2DTimeline()
	: Anim2DEditorPanel("Timeline", "##Anim2DTimeline")
{
}

Anim2DTimeline::~Anim2DTimeline()
{
}

void Anim2DTimeline::render_tick()
{
	//assert(nullptr != GetTarget());

	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());

	if(nullptr == m_AtlasBrowser)
		m_AtlasBrowser = CImGuiMgr::GetInst()->FindEditorUI<Anim2DAtlasBrowser>("AtlasBrowser");

	// ======================================================================================
	//! 1. 애님 프레임 개수 보여주기
	//- Atlas Browser에서 선택한 애님 프레임 개수 보여주기
	// 
	//! 2. 애님 프레임 타임라인 만들기
	////- 프레임 영역 윈도우 만들기 (바탕)
	//- 그 안에 들어가는 프레임 영역 만들기
	//- 프레임에 해당하는 아틀라스 부분 보여주기
	//- offset이나 duration 등등 옵션값 조정하기
	// ======================================================================================

	const vector<int>& pFrames = m_AtlasBrowser->GetVecClickedCellIdx();
	int frameCount = pFrames.size();

	//! 1. 애님 프레임 개수 보여주기
	ImGui::BulletText(u8"Frame 개수 : ");
	ImGui::SameLine();
	ImGui::TextColored(ImVec4(1.f, 0.85f, 0.2f, 1.f), "%zu", frameCount);

	//! 2-1. 프레임 개수만큼 프레임 영역 만들기
	// 프레임 하나의 크기와 간격
	float frameWidth = 200.0f;
	float frameHeight = 300.0f;
	float frameGap = 0.f;

	// 프레임들이 가로로 담기는 테이블
	ImGuiTableFlags tableFlags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_ScrollX;
	if (frameCount > 0 && ImGui::BeginTable("##Frame", frameCount, tableFlags))
	{
		// 프레임들의 크기나 간격을 미리 설정
		for (int i = 0; i < frameCount; ++i)
		{
			ImGui::TableSetupColumn("##col", ImGuiTableColumnFlags_WidthFixed, frameWidth + frameGap); // 가로 + 가로 여백
		}

		ImGui::TableNextRow(); // 다시 첫번째 프레임으로

		//! 2-2. 프레임 영역 채우기 (해당 프레임 텍스쳐)		
		Ptr<CTexture> pAtlasTex = m_AtlasBrowser->GetSelectedAtlasTex();

		for (int i = 0; i < frameCount; ++i) 
		{
			ImGui::TableSetColumnIndex(i); // 해당 프레임으로 포커싱

			ImGui::BeginChild(("##frame" + std::to_string(i)).c_str(), ImVec2(frameWidth, frameHeight), true, ImGuiWindowFlags_NoScrollbar);	
			ImGui::Text("Frame %d", i);
			
			ImGui::Spacing();


			ImGui::EndChild();
		}
		ImGui::EndTable();
	}

}

//pObj->Animator2D()->Create(L"IDLE_FRONT", pAltasTex, Vec2(120.f, 130.f), Vec2(0.f, 0.f), Vec2(0.f, 0.f), 3, 10);