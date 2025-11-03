#include "pch.h"
#include "AtlasView.h"

#include <Engine/CKeyMgr.h>
#include <Engine/CTileMap.h>
#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

// 기능=======================================
//	1.	L Ctrl을 누른 채로 마우스 휠
//  -   Atals Texture 확대/축소
//  
//  2. 아틀라스 텍스쳐 더블클릭 시,
//  -  해당 타일 인덱스 받아옴(마우스 브러쉬가 해당 타일로 변경됨)
// ===========================================

AtlasView::AtlasView()
	: TileMapEditorPanel("AtlasView", "##TileMapEditorAtlasView")
	, m_DefaultScale(300.f)
	, m_ZoomScale(1.f)
	, m_ClickedTileIdx(-1)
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
	float render_width = m_DefaultScale * m_ZoomScale; // 휠 배율 적용
	float render_height = render_width * ratio;

	ImGui::Image(pAtlasTex->GetSRV().Get(), ImVec2(render_width, render_height), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));

	// GetItemRectMin() 함수는 가장 최근에 추가된 ImGui 아이템의 좌상단 좌표를 반환하는 함수.
	// GetItemRectMax() 함수는 가장 최근에 추가된 ImGui 아이템의 우하단 좌표를 반환하는 함수.
	// ( 현재 활성화된 윈도우 기준이 아니라 화면 전체 기준! == MousePos 기준과 동일)
	m_AtlasTopLeft = Vec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
	m_AtlasDownRight = Vec2(ImGui::GetItemRectMax().x, ImGui::GetItemRectMax().y);
	ImGui::Text("Atlas Top Left");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_AtlasTopLeft", m_AtlasTopLeft, "%.f", ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("Atlas Down Right");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_AtlasDownRight", m_AtlasDownRight, "%.f", ImGuiInputTextFlags_ReadOnly);

	// GetMousePos() 함수는 화면 전체 기준 마우스 좌표를 반환하는 함수.
	Vec2 pMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);
	ImGui::Text("Mouse Pos");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputFloat2("##AtlasView_CurMousePos", pMousePos, "%.f", ImGuiInputTextFlags_ReadOnly);

	ImGui::Text("Clicked Tile Idx");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputInt("##AtlasView_ClickedTileIdx", &m_ClickedTileIdx, 0, 0, ImGuiInputTextFlags_ReadOnly);

	//! Atlas Tile Size에 맞춰 Grid 그리기
	ImDrawList* draw_list = ImGui::GetWindowDrawList();

	// Grid 가로 줄 그리기
	for (int i = 0; i <= pTileMap->GetAtlasGridCount().y; ++i)
	{
		ImVec2 start = ImVec2(m_AtlasTopLeft.x, m_AtlasTopLeft.y + i * (render_height / pTileMap->GetAtlasGridCount().y));
		ImVec2 end = ImVec2(m_AtlasDownRight.x, m_AtlasTopLeft.y + i * (render_height / pTileMap->GetAtlasGridCount().y));
		draw_list->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
	}

	// Grid 세로 줄 그리기
	for (int i = 0; i <= pTileMap->GetAtlasGridCount().x; ++i)
	{
		ImVec2 start = ImVec2(m_AtlasTopLeft.x + i * (render_width / pTileMap->GetAtlasGridCount().x), m_AtlasTopLeft.y);
		ImVec2 end = ImVec2(m_AtlasTopLeft.x + i * (render_width / pTileMap->GetAtlasGridCount().x), m_AtlasDownRight.y);
		draw_list->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
	}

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

	//! 마우스 더블클릭 하면, 클릭한 타일 인덱스를 알아냄
	if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
	{
		GetClickedTileIndex();
	}
	
}

void AtlasView::GetClickedTileIndex()
{
	// GetMousePos() 함수는 화면 전체 기준 마우스 좌표를 반환하는 함수.
	Vec2 pMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);

	// 아틀라스 좌상단 좌표와 현재 마우스 위치의 offset
	Vec2 offsetMousePos = pMousePos - m_AtlasTopLeft;

	CTileMap* pTileMap = GetTarget()->TileMap();
	Ptr<CTexture> pAtlas = pTileMap->GetAtlasTex();

	// Atlas View에서 렌더하는 아틀라스의 크기는 => 기본값 * 줌 스케일 (가로 기준)
	// 이 값을 원본 아틀라스 크기로 나누면 => 렌더 크기의 비율을 알 수 있음.
	// 이 비율을 토대로 아틀라스가 커지더라도 올바르게 타일의 인덱스를 구할 수 있다.
	float renderWidth = m_DefaultScale * m_ZoomScale;
	float renderRatio = renderWidth / pAtlas->GetWidth();

	// 아틀라스 원본의 타일 한 칸 크기를 가져와
	// 위에서 구한 비율값을 곱해
	// 아틀라스 뷰에 렌더되는 타일 한 칸의 크기를 구할 수 있음.
	Vec2 pAtlasTileSize = pTileMap->GetAtlasTileSize();
	pAtlasTileSize *= renderRatio;

	int Col = (int)offsetMousePos.x / (int)pAtlasTileSize.x;
	int Row = (int)offsetMousePos.y / (int)pAtlasTileSize.y;

	// 아틀라스 텍스쳐 밖을 클릭하면 씹어버림.
	if (offsetMousePos.x < 0.f || pTileMap->GetAtlasGridCount().x <= Col
		|| offsetMousePos.y < 0.f || pTileMap->GetAtlasGridCount().y <= Row)
	{
		return;
	}

	m_ClickedTileIdx = pTileMap->GetAtlasGridCount().x * Row + Col;
}