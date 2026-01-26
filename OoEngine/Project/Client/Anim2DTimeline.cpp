#include "pch.h"
#include "Anim2DTimeline.h"

#include <Engine/CAnim.h>
#include "Anim2DEditor.h"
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

	const vector<int>& pFrames = GetOwnerEditor()->GetVecClickedIdx();
	int frameCount = pFrames.size();
	
	// 기존 프레임 개수보다 AtlasBrowser에서 가져온 프레임 개수가 크다면 프레임이 새로 추가됐다는 뜻
	// 고로 벡터 리사이즈
	if (GetOwnerEditor()->GetVecAnimFrms().size() < frameCount)
	{
		tAnimFrm pFrm;
		tTimelineRender pRdr;
		GetOwnerEditor()->AddVecAnimFrms(pFrm);
		GetOwnerEditor()->AddVecFrmRender(pRdr);
		GetOwnerEditor()->GetVecFrmRender().resize(frameCount);
		GetOwnerEditor()->GetVecAnimFrms()[frameCount - 1].Duration = 0.1f; // Duration 기본값 0.1로 설정
	}

	//! 1. 애님 프레임 개수 보여주기
	ImGui::BulletText(u8"Frame 개수 : ");
	ImGui::SameLine();
	ImGui::TextColored(ImVec4(1.f, 0.85f, 0.2f, 1.f), "%zu", frameCount);

	//! 2-1. 프레임 개수만큼 프레임 영역 만들기
	// 프레임 하나의 크기와 간격
	float frameWidth = 200.0f;
	float frameHeight = 350.0f;
	float frameGap = 0.f;

	// 프레임들이 가로로 담기는 테이블
	ImGuiTableFlags tableFlags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_ScrollX;
	if (GetOwnerEditor()->GetVecAnimFrms().size() > 0 && ImGui::BeginTable("##Frame", GetOwnerEditor()->GetVecAnimFrms().size(), tableFlags))
	{
		// 프레임들의 크기나 간격을 미리 설정
		for (int i = 0; i < GetOwnerEditor()->GetVecAnimFrms().size(); ++i)
		{
			ImGui::TableSetupColumn("##col", ImGuiTableColumnFlags_WidthFixed, frameWidth + frameGap); // 가로 + 가로 여백
		}

		ImGui::TableNextRow(); // 다시 첫번째 프레임으로

		//! 2-2. 프레임 영역 채우기
		Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();

		for (int i = 0; i < GetOwnerEditor()->GetVecAnimFrms().size(); ++i)
		{
			ImGui::TableSetColumnIndex(i); // 해당 프레임으로 포커싱

			ImGui::BeginChild(("##frame" + std::to_string(i)).c_str(), ImVec2(frameWidth, ImGui::GetContentRegionAvail().y), true, ImGuiWindowFlags_NoScrollbar);
			{
				ImGui::Text("Frame %d", i);

				ImGui::Separator();
				ImGui::Spacing();

				// 이미지 렌더링
				RenderAtlasFrame(i);
				
				//! tAnimFrm 옵션값 설정하기
				// SliceSize, LeftTop, offset, Duration 설정하기
				ImGui::Separator();
				
				// SliceSize는 AtlasBrowser에서 Grid 개수 정할 때 정해지기 때문에 --> 읽기 전용
				ImGui::BulletText("Slice Size");				
				int tempSliceSize[2] = {m_curAnimAtlasSliceSize.x, m_curAnimAtlasSliceSize.y};
				ImGui::BeginDisabled(true);
				ImGui::DragInt2("##SliceSize", tempSliceSize);
				ImGui::EndDisabled();
				GetOwnerEditor()->GetVecAnimFrms()[i].vSliceSize = Vec2(tempSliceSize[0], tempSliceSize[1]);

				ImGui::Spacing();

				ImGui::BulletText("Left Top");
				int tempLeftTop[2] = { GetOwnerEditor()->GetVecAnimFrms()[i].vLeftTop.x, GetOwnerEditor()->GetVecAnimFrms()[i].vLeftTop.y };
				ImGui::BeginDisabled(true);
				ImGui::DragInt2("##LeftTop", tempLeftTop);
				ImGui::EndDisabled();
				GetOwnerEditor()->GetVecAnimFrms()[i].vLeftTop = Vec2(tempLeftTop[0], tempLeftTop[1]);

				ImGui::Spacing();

				ImGui::BulletText("Offset");
				int tempOffset[2] = { GetOwnerEditor()->GetVecAnimFrms()[i].vOffset.x, GetOwnerEditor()->GetVecAnimFrms()[i].vOffset.y };
				ImGui::DragInt2("##Offset", tempOffset);
				GetOwnerEditor()->GetVecAnimFrms()[i].vOffset = Vec2(tempOffset[0], tempOffset[1]);

				ImGui::Spacing();

				ImGui::BulletText("Duration (sec))");
				ImGui::DragFloat("##Duration", &GetOwnerEditor()->GetVecAnimFrms()[i].Duration, 0.01f);
			}
			ImGui::EndChild();
		}
		ImGui::EndTable();
	}
}

void Anim2DTimeline::RenderAtlasFrame(int _FrmIdx)
{
	const vector<int>& pVecAtlasIdx = GetOwnerEditor()->GetVecClickedIdx();
	Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();

	const int pGridX = m_AtlasBrowser->GetGridX();
	const int pGridY = m_AtlasBrowser->GetGridY();

	// 현재 프레임이 아틀라스에서 몇 번째 행, 열인지 구함
	int pAtlasIdx = pVecAtlasIdx[_FrmIdx];
	int pRow = pAtlasIdx / pGridX;
	int pCol = pAtlasIdx % pGridX;

	// 원본 아틀라스 텍스쳐에서 현재 프레임에 해당하는 LeftTop, DownRight와 그것들의 UV를 구함
	ImVec2 pLeftTop = ImVec2(m_curAnimAtlasSliceSize.x * pCol, m_curAnimAtlasSliceSize.y * pRow);
	ImVec2 pDownRight = ImVec2(pLeftTop.x + m_curAnimAtlasSliceSize.x, pLeftTop.y + m_curAnimAtlasSliceSize.y);

	// 오프셋 적용
	ImVec2 pOffset = ImVec2(GetOwnerEditor()->GetVecAnimFrms()[_FrmIdx].vOffset.x, GetOwnerEditor()->GetVecAnimFrms()[_FrmIdx].vOffset.y);
	
	GetOwnerEditor()->GetVecAnimFrms()[_FrmIdx].vLeftTop = Vec2(pLeftTop.x, pLeftTop.y); // tAnimFrm에는 offset을 leftTop에 적용하면 안 됨. shader에서 따로 계산하기 때문.

	pLeftTop.x -= pOffset.x; pLeftTop.y -= pOffset.y;
	pDownRight.x -= pOffset.x; pDownRight.y -= pOffset.y;


	ImVec2 pUVLeftTop = ImVec2(pLeftTop.x / pAtlasTex->GetWidth(), pLeftTop.y / pAtlasTex->GetHeight());
	ImVec2 pUVDownRight = ImVec2(pDownRight.x / pAtlasTex->GetWidth(), pDownRight.y / pAtlasTex->GetHeight());

	// 렌더되는 크기는 Max (184, 180)으로 임의로 정함.
	// 가로가 더 길다면 가로를 기준으로, 세로가 더 길다면 세로를 기준으로 렌더되는 크기를 정함
	float pRatio = m_curAnimAtlasSliceSize.x / m_curAnimAtlasSliceSize.y;
	ImVec2 pFrameRenderSize;

	if (m_curAnimAtlasSliceSize.x > m_curAnimAtlasSliceSize.y)
		pFrameRenderSize = ImVec2(184.f, 184 * 1 / pRatio);
	else
		pFrameRenderSize = ImVec2(180.f * pRatio, 180.f);

	// 프레임 이미지 렌더
	ImGui::Image(pAtlasTex->GetSRV().Get(), pFrameRenderSize, pUVLeftTop, pUVDownRight);

	GetOwnerEditor()->GetVecFrmRender()[_FrmIdx].FrameRenderSize = pFrameRenderSize;
	GetOwnerEditor()->GetVecFrmRender()[_FrmIdx].pUVLeftTop = pUVLeftTop;
	GetOwnerEditor()->GetVecFrmRender()[_FrmIdx].pUVDownRight = pUVDownRight;
}

void Anim2DTimeline::ResetTimeline()
{
	GetOwnerEditor()->ResetVecAnimFrms();
	GetOwnerEditor()->ResetVecFrmRender();

}

void Anim2DTimeline::LoadAnimFrmData()
{
	if (nullptr == m_AtlasBrowser)
		m_AtlasBrowser = CImGuiMgr::GetInst()->FindEditorUI<Anim2DAtlasBrowser>("AtlasBrowser");

	Ptr<CTexture> pAtlasTex = GetOwnerEditor()->GetSelectedAtlasTex();
	vector<tAnimFrm>& pFrms = GetOwnerEditor()->GetVecAnimFrms();
	const vector<int>& pVecAtlasIdx = GetOwnerEditor()->GetVecClickedIdx();

	// SliceSize
	m_curAnimAtlasSliceSize = pFrms[0].vSliceSize;

	// Grid 칸 수
	const int pGridX = m_AtlasBrowser->GetGridX();
	const int pGridY = m_AtlasBrowser->GetGridY();

	for (int i = 0; i < pFrms.size(); ++i)
	{
		// 현재 프레임이 아틀라스에서 몇 번째 행,열인지 구함
		int pAtlasIdx = pVecAtlasIdx[i];
		int pRow = pAtlasIdx / pGridX;
		int pCol = pAtlasIdx % pGridX;

		ImVec2 pLeftTop = ImVec2(pFrms[i].vLeftTop.x, pFrms[i].vLeftTop.y); // (픽셀 좌표)
		ImVec2 pDownRight = ImVec2(pFrms[i].vLeftTop.x + m_curAnimAtlasSliceSize.x, pFrms[i].vLeftTop.y + m_curAnimAtlasSliceSize.y);

		// 오프셋 적용
		pLeftTop.x += pFrms[i].vOffset.x;
		pLeftTop.y += pFrms[i].vOffset.y;
		pDownRight.x += pFrms[i].vOffset.x;
		pDownRight.y += pFrms[i].vOffset.y;	
		
		// UV 기준 leftTop, DownRight 구함
		ImVec2 pLeftTopUV = ImVec2(pLeftTop.x / pAtlasTex->GetWidth(), pLeftTop.y / pAtlasTex->GetHeight());
		ImVec2 pDownRightUV = ImVec2(pDownRight.x / pAtlasTex->GetWidth(), pDownRight.y / pAtlasTex->GetHeight());

		/// 렌더되는 크기는 Max (184, 180)으로 임의로 정함.
		// 가로가 더 길다면 가로를 기준으로, 세로가 더 길다면 세로를 기준으로 렌더되는 크기를 정함
		float pRatio = m_curAnimAtlasSliceSize.x / m_curAnimAtlasSliceSize.y;
		ImVec2 pFrameRenderSize;
		
		if (m_curAnimAtlasSliceSize.x > m_curAnimAtlasSliceSize.y)
			pFrameRenderSize = ImVec2(184.f, 184 * 1 / pRatio);
		else
			pFrameRenderSize = ImVec2(180.f * pRatio, 180.f);

		// Timeline Render로 보내는 데이터
		tTimelineRender pRdr;
		pRdr.FrameRenderSize = pFrameRenderSize;
		pRdr.pUVLeftTop = pLeftTopUV;
		pRdr.pUVDownRight = pDownRightUV;

		GetOwnerEditor()->AddVecFrmRender(pRdr);
	}
}