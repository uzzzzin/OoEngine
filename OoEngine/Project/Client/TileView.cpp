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
	, m_ClickedTileIdx(-1)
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
	m_CapturedTexTopLeft = Vec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
	m_CapturedTexDownRight = Vec2(ImGui::GetItemRectMax().x, ImGui::GetItemRectMax().y);

	// Clicked Tile Idx 확인용
	ImGui::Text("Clicked Tile Idx");
	ImGui::SameLine(140);
	ImGui::SetNextItemWidth(300);
	ImGui::InputInt("##TileView_ClickedTileIdx", &m_ClickedTileIdx, 0, 0, ImGuiInputTextFlags_ReadOnly);

	//! Tile Size에 맞춰 Grid 그리기
	// Grid 가로 줄 그리기
	for (int i = 0; i <= pTileMap->GetGridCount().y; ++i)
	{
		ImVec2 start = ImVec2(m_CapturedTexTopLeft.x, m_CapturedTexTopLeft.y + i * (m_CapturedTexRenderHeight / pTileMap->GetGridCount().y));
		ImVec2 end = ImVec2(m_CapturedTexDownRight.x, m_CapturedTexTopLeft.y + i * (m_CapturedTexRenderHeight / pTileMap->GetGridCount().y));
		ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
	}

	// Grid 세로 줄 그리기
	for (int i = 0; i <= pTileMap->GetGridCount().x; ++i)
	{
		ImVec2 start = ImVec2(m_CapturedTexTopLeft.x + i * (m_CapturedTexRenderWidth / pTileMap->GetGridCount().x), m_CapturedTexTopLeft.y);
		ImVec2 end = ImVec2(m_CapturedTexTopLeft.x + i * (m_CapturedTexRenderWidth / pTileMap->GetGridCount().x), m_CapturedTexDownRight.y);
		ImGui::GetWindowDrawList()->AddLine(start, end, IM_COL32(255, 50, 50, 150), 2.5f);
	}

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
		GetClickedTileIndex();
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

void TileView::GetClickedTileIndex()
{
	CTileMap* pTileMap = GetTarget()->TileMap();

	if (nullptr == pTileMap->GetCapturedTex())
		return;

	Ptr<CTexture> pCapturedTex = pTileMap->GetCapturedTex();

	// GetMousePos() 함수는 화면 전체 기준 마우스 좌표를 반환하는 함수.
	Vec2 pMousePos = Vec2(ImGui::GetMousePos().x, ImGui::GetMousePos().y);

	// 캡쳐 텍스쳐 좌상단 좌표와 현재 마우스 위치의 offset
	Vec2 offsetMousePos = pMousePos - m_CapturedTexTopLeft;

	// 캡쳐 텍스쳐가 화면에 렌더되는 크기와 실제 크기의 비율
	float renderRatio = m_CapturedTexRenderWidth / pCapturedTex->GetWidth();

	// 캡쳐드 텍스쳐를 행, 열 개수로 나눠 실제 렌더되는 타일 한 칸 크기를 구함.
	// 위에서 구한 렌더 비율값을 곱해 TileView에 렌더되는 타일 한 칸의 크기를 구할 수 있다.
	Vec2 pCurTileSize = Vec2(pCapturedTex->GetWidth() / pTileMap->GetGridCount().x, pCapturedTex->GetHeight() / pTileMap->GetGridCount().y);
	pCurTileSize *= renderRatio;

	int Col = (int)(offsetMousePos.x / pCurTileSize.x);
	int Row = (int)(offsetMousePos.y / pCurTileSize.y);

	// 캡쳐 텍스쳐 범위를 벗어나버리면 클릭 씹기
	if (offsetMousePos.x < 0.f || pTileMap->GetGridCount().x <= Col
		|| offsetMousePos.y < 0.f || pTileMap->GetGridCount().y <= Row)
	{
		// 다른 창에 있을 때는 클릭이 씹혀야 함
		if (false == ImGui::IsWindowFocused())
			return;

		m_ClickedTileIdx = -1;
		return;
	}

	m_ClickedTileIdx = pTileMap->GetGridCount().x * Row + Col;

	int curAtlasIdx = GetAtlasView()->GetCurClickedIdx();

	if (-1 == curAtlasIdx)
	{
		//TODO erase
		return;
	}
	
	pTileMap->PaintTileIdx(Row, Col, curAtlasIdx);
}