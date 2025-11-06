#include "pch.h"
#include "TileView.h"

#include <Engine/CTileMap.h>
#include "AtlasView.h"
#include "TileMapDetail.h"

// 기능=======================================
//	1.	창 현재 포커싱 && L Ctrl을 누른 채로 마우스 휠
//  -   Captured Texture 확대/축소
// ===========================================

TileView::TileView()
	: TileMapEditorPanel("TileView","##TileMapEditorTileView")
	, m_DefaultScale(300.f)
	, m_ZoomScale(1.f)
{
}

TileView::~TileView()
{
}

void TileView::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();

	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

	Ptr<CTexture> pCaptureTex = pTileMap->GetCapturedTex();

	float ratio = pTileMap->GetGridCount().y / pTileMap->GetGridCount().x;

	// UI에 보여질 텍스쳐 사이즈
	m_CapturedTexRenderWidth = m_DefaultScale * m_ZoomScale; // 휠 배율 적용
	m_CapturedTexRenderHeight = m_CapturedTexRenderWidth * ratio;

	if (nullptr != pCaptureTex)
	{
		ImGui::Image(pCaptureTex->GetSRV().Get(), ImVec2(m_CapturedTexRenderWidth, m_CapturedTexRenderHeight), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), ImGui::GetStyleColorVec4(ImGuiCol_Text), ImVec4(1.f, 0.f, 0.f, 1.f));
	}
	else
	{
		ImGui::Image(nullptr, ImVec2(m_CapturedTexRenderWidth, m_CapturedTexRenderHeight), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f), ImGui::GetStyleColorVec4(ImGuiCol_Text), ImVec4(1.f, 0.f, 0.f, 1.f));
	}

	// 이미지의 좌상단, 우하단 좌표
	m_AtlasTopLeft = Vec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
	m_AtlasDownRight = Vec2(ImGui::GetItemRectMax().x, ImGui::GetItemRectMax().y);

	//! 마우스 휠에 따라 Texture 확대/축소 하기
	if (0.f < ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) // == KEY_PRESSED(KEY::LCTRL)
	{
		m_ZoomScale += 0.05f;

		// 최대 3배 줌 가능
		if (3.f < m_ZoomScale)
			m_ZoomScale = 3.f;
	}
	else if (0.f > ImGui::GetIO().MouseWheel && ImGui::IsWindowFocused() && ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
	{
		m_ZoomScale -= 0.05f;

		if (0.2 > m_ZoomScale)
			m_ZoomScale = 0.5f;
	}

	//! 마우스 더블클릭 하면, 
	if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
	{
		//GetClickedTileIndex();
	}
}

void TileView::DeActivate()
{
	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

	if (nullptr != pTileMap)
	{
		pTileMap->SetTileMapCapture(false);
	}
}
