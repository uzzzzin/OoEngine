#include "pch.h"
#include "Animator2DUI.h"

#include <Engine/CAnimator2D.h>
#include <Engine/CAnim.h>
#include <Anim2DEditor.h>

Animator2DUI::Animator2DUI()
	: ComponentUI("Animator2D", "##Animator2DUI", COMPONENT_TYPE::ANIMATOR2D)
	, startOffset(140)
	, windowFullSizeX(0)
{
}

Animator2DUI::~Animator2DUI()
{
}

void Animator2DUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
	
	//TODO 0. 현재 GO가 실행하고 있는 애니메이션
	// 애니메이션 키, 프레임 개수?, 총 Duration?, 반복 여부
	//TODO 1. GO가 들고 있는 Anim 리스트
	//TODO 2. Anim 삭제 -> 리스트 요소 우클릭하면 삭제?
	//TODO 3. Anim 추가 -> AnimMaker 띄우기

	CAnimator2D* pAnimator = GetTarget()->Animator2D();
	assert(pAnimator);

	// 현재 Animation 정보
	ImGui::SeparatorText(u8"현재 Play Anim"); // --------------------------------------------
	CAnim* pCurAnim = pAnimator->GetCurAnim();
	
	CurAnimUI(); // <-- 현재 애님 정보 UI는 여기에 있어요!!
	ImGui::Text(u8"Anim Repeat");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	bool AnimRepeat = pAnimator->GetAnimRepeat();
	ImGui::Checkbox("##Animator2DUIAnimRepeat", &AnimRepeat); // ReadOnly

	ImGui::SeparatorText(u8"보유 Anim List"); // --------------------------------------------

	if (ImGui::Button(u8"새 Anim 추가 ( Open AnimEditor )", ImVec2(windowFullSizeX -30, 30)))
	{
		//TODO 어떻게 Anim Editor를 열 것인지..
		Anim2DEditor* pAnim2DEditor = CImGuiMgr::GetInst()->FindEditorUI<Anim2DEditor>("Anim2DEditor");
		pAnim2DEditor->SetActive(true);
		pAnim2DEditor->SetTarget(GetTarget());
		pAnim2DEditor->SetMode(ANIM2D_NEW);
	}

	ImGui::Separator(); // --------------------------------------------------------------------
	ImGui::SetNextItemWidth(windowFullSizeX - 30);
	if (ImGui::BeginListBox("##Animator2DAnimList"))
	{
		// Anim List 채우기
		for (const auto& pair : pAnimator->GetMapAnim())
		{
			if (ImGui::Selectable(ToString(pair.first).c_str(), false))
			{
				// 클릭하면 팝업 열기
				ImGui::OpenPopup("AnimClickedPopup");
				clickedAnimListKey = pair.first;
			}
		}

		// 팝업
		if (ImGui::BeginPopup("AnimClickedPopup"))
		{
			if (ImGui::MenuItem(u8"Anim 삭제"))
			{
				pAnimator->Delete(clickedAnimListKey);
			}

			if (ImGui::MenuItem(u8"Anim 편집"))
			{
				//pAnimator->Delete(clickedAnimListKey);
				Anim2DEditor* pAnim2DEditor = CImGuiMgr::GetInst()->FindEditorUI<Anim2DEditor>("Anim2DEditor");
				pAnim2DEditor->SetActive(true);
				pAnim2DEditor->SetTarget(GetTarget());
				pAnim2DEditor->SetMode(ANIM2D_EDIT);
				pAnim2DEditor->SetAnimKey(ToString(clickedAnimListKey).c_str());
				pAnim2DEditor->LoadAnimFrmData();
			}

			ImGui::EndPopup();
		}

		ImGui::EndListBox();
	}

}

void Animator2DUI::CurAnimUI()
{
	CAnimator2D* pAnimator = GetTarget()->Animator2D();
	assert(pAnimator);

	CAnim* pCurAnim = pAnimator->GetCurAnim();

	if(nullptr != pCurAnim)
	{
		ImGui::Text(u8"Key");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
		wstring pCurAnimKey = pAnimator->FindAnimKey(pAnimator->GetCurAnim());
		ImGui::InputText("##Animator2DUICurAnimKey", (char*)ToString(pCurAnimKey).c_str(), ToString(pCurAnimKey).capacity(), ImGuiInputTextFlags_ReadOnly);

		ImGui::Text(u8"Anim Frame Count");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
		int curAnimFrameCount = pAnimator->GetCurAnim()->GetVecFrm().size();
		ImGui::InputInt("##Animator2DUICurAnimFrameCount", &curAnimFrameCount, 0, 0, ImGuiInputTextFlags_ReadOnly);
	}
	else
	{
		// UI Disabled, Dummy값 집어넣기
		ImGui::BeginDisabled(true);
		{
			ImGui::Text(u8"Key");
			ImGui::SameLine(startOffset);
			ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
			string dummyKey;
			ImGui::InputText("##Animator2DUIDummyKey", (char*)dummyKey.c_str(), dummyKey.capacity(), ImGuiInputTextFlags_ReadOnly);

			ImGui::Text(u8"Anim Frame Count");
			ImGui::SameLine(startOffset);
			ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
			int dummyCount = 0;
			ImGui::InputInt("##Animator2DUIDummyFrameCount", &dummyCount, 0, 0, ImGuiInputTextFlags_ReadOnly);
		}
		ImGui::EndDisabled();
	}
}