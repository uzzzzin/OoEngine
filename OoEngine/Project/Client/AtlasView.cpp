#include "pch.h"
#include "AtlasView.h"

#include <Engine/CKeyMgr.h>
#include <Engine/CTileMap.h>
#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

// 기능=======================================
//	1.	L Ctrl을 누른 채로 마우스 휠
//-->	Atals Texture 확대/축소
// ===========================================

AtlasView::AtlasView()
	: TileMapEditorPanel("AtlasView", "##TileMapEditorAtlasView")
	, m_ZoomScale(1.f)
{
}

AtlasView::~AtlasView()
{
}

void AtlasView::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();

	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

	if (nullptr == pTileMap->GetAtlasTex())
	{
		ImGui::Text(u8"Atlas Texture를 지정해주세요!!");
		ImGui::Text(u8"Atlas Texture를 지정해주세요!!");
		return;
	}

	//! Atlas Texture 띄우기
	Ptr<CTexture> pAtlasTex = pTileMap->GetAtlasTex();

	// 원본 텍스쳐 사이즈
	float tex_width = pAtlasTex->GetWidth();
	float tex_height = pAtlasTex->GetHeight();
	
	float ratio = tex_height / tex_width;

	// UI에 보여질 텍스쳐 사이즈
	float render_width = 300.f * m_ZoomScale; // 휠 배율 적용
	float render_height = render_width * ratio;

	ImGui::Image(pAtlasTex->GetSRV().Get(), ImVec2(render_width, render_height), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

	//! 마우스 휠에 따라 Texture 확대/축소 하기
	if (0.f < ImGui::GetIO().MouseWheel && ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) // == KEY_PRESSED(KEY::LCTRL)
	{
		m_ZoomScale += 0.05f;

		// 최대 3배 줌 가능
		if (3.f < m_ZoomScale)
			m_ZoomScale = 3.f;
	}
	else if( 0.f > ImGui::GetIO().MouseWheel && ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
	{
		m_ZoomScale -= 0.05f;

		if (0.2 > m_ZoomScale)
			m_ZoomScale = 0.5f;
	}
	
}
