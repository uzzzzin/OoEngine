#include "pch.h"
#include "TileMapDetail.h"

#include <Engine/CTileMap.h>

#include "TileView.h"
#include "AtlasView.h"
#include "ParamUI.h"
#include <ListUI.h>

TileMapDetail::TileMapDetail()
	: TileMapEditorPanel("TileMapDetail", "##TileMapEditorTileMapDetail")
	, startOffset(110)
	, windowFullSizeX(0)
{
}

TileMapDetail::~TileMapDetail()
{
}

void TileMapDetail::render_tick()
{
	// Target DragDrop이 여기에 들어있어요
	TileMapEditorPanel::render_tick();

	if (nullptr == GetTarget() || nullptr == GetTarget()->GetComponent(COMPONENT_TYPE::TILEMAP))
		return;

	CTileMap* pTileMap = GetTarget()->TileMap();

	windowFullSizeX = ImGui::GetWindowSize().x - 4 - 200; // (4는 오프셋)

	ImGui::SeparatorText("< Grid >"); // =============================================

	//! Tile Grid Count
	ImGui::Text(u8"Tile Grid"); 
	if (ImGui::IsItemHovered()) ImGui::SetTooltip(u8"타일맵의 가로, 세로 개수");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	int arr[2] = { pTileMap->GetGridCount().x, pTileMap->GetGridCount().y };
	if(ImGui::InputInt2("##TileMapDetailTileGrid", arr))
		pTileMap->SetGridCount(arr[0], arr[1]);

	//! Tile Size
	ImGui::Text(u8"Tile Size");
	if (ImGui::IsItemHovered()) ImGui::SetTooltip(u8"타일맵 한 칸의 사이즈");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	Vec2 pTileSize = pTileMap->GetTileSize();
	if(ImGui::InputFloat2("##TileMapDetailTileSize", pTileSize))
		pTileMap->SetTileSize(pTileSize);

	ImGui::Spacing();
	ImGui::Spacing();
	ImGui::SeparatorText("< Atlas Texture >"); // =============================================

	//! Read-Only / Atlas Texture Key
	Ptr<CTexture> pAtlasTex = pTileMap->GetAtlasTex();
	string AtlasName;
	if (nullptr != pAtlasTex)
	{
		AtlasName = ToString(pAtlasTex->GetKey());
	}
	ImGui::Text(u8"Key");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset -35);
	ImGui::InputText("##TileMapDetailAtlasTexture", (char*)AtlasName.c_str(), AtlasName.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! Atlas Texture Select
	ImGui::SameLine();
	if (ImGui::Button("##TileMapDetailAtlasTextureSelectButton", ImVec2(19, 19)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if (true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);
				pListUI->SetModalSize(ImVec2(400, 500));

				vector<string> vecTitles;
				CAssetMgr::GetInst()->GetAssetNames(ASSET_TYPE::TEXTURE, vecTitles);
				pListUI->AddItem(vecTitles);
				pListUI->RegisterDBClickDelegate(this, (UI_DELEGATE_PARAM1)&TileMapDetail::OnTextureSelected);
			}
			else
			{
				pListUI->SetActive(false);
			}
		}
	}

	//! Read-Only / Atlas Texture Resolution
	ImGui::Text("Resolution");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	Vec2 pAtlasResol;
	if (nullptr != pAtlasTex)
		pAtlasResol = Vec2(pAtlasTex->GetWidth(), pAtlasTex->GetHeight());
	ImGui::InputFloat2("##TileMapDetailAtlasTextureResolution", pAtlasResol, 0, ImGuiInputTextFlags_ReadOnly);
	
	////! Atlas Texture Image
	// 차피 AtlasView 에서 보여줄 것이기 때문에 지움
	//if (nullptr == pAtlasTex)
	//{
	//	// Texture가 없을 땐 테두리만 그릴 거라 Dummy를 냅둠.
	//	ImGui::Dummy(ImVec2(120.f, 120.f));

	//	ImVec2 min = ImGui::GetItemRectMin();
	//	ImVec2 max = ImGui::GetItemRectMax();
	//	ImGui::GetWindowDrawList()->AddRect(min, max, IM_COL32(100, 100, 100, 255), 0.f, 0, 1.8f);
	//}
	//else
	//{
	//	// 원본 텍스쳐 사이즈
	//	float tex_width = pAtlasTex->GetWidth();
	//	float tex_height = pAtlasTex->GetHeight();
	//	float ratio = tex_height / tex_width;

	//	// UI에 보여질 텍스쳐 사이즈
	//	float render_width = 120.f;
	//	float render_height = render_width * ratio;

	//	ImGui::Image(pAtlasTex->GetSRV().Get(), ImVec2(render_width, render_height), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
	//}

	ImGui::Spacing();
	ImGui::SeparatorText("< Atlas Texture Grid >"); // =============================================

	if (nullptr == pAtlasTex)
	{
		ImGui::Text(u8"Atlas Texture를 지정해주세요!!");
		ImGui::Text(u8"Atlas Texture를 지정해주세요!!");
	}
	else
	{
		//! Atlas Grid Size
		ImGui::Text(u8"Atlas Grid Size");
		if (ImGui::IsItemHovered()) ImGui::SetTooltip(u8"아틀라스 텍스쳐에서의 한 칸의 크기");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
		Vec2 pAtlasTileSize = pTileMap->GetAtlasTileSize();
		if(ImGui::InputFloat2("##TileMapDetailAtlasTileSize",pAtlasTileSize, "%.f"))
			pTileMap->SetAtlasTileSize(pAtlasTileSize);

		//! Read-Only / Atlas Grid Count
		ImGui::Text(u8"Atlas Grid");
		if (ImGui::IsItemHovered()) ImGui::SetTooltip(u8"ReadOnly - 아틀라스 텍스쳐에서 몇 칸으로 나뉘는지, 가로 세로");
		ImGui::SameLine(startOffset);
		ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
		Vec2 AtlasGridCount = pTileMap->GetAtlasGridCount();
		ImGui::InputFloat2("##TileMapDetailAtlasGrid", AtlasGridCount,"%.f", ImGuiInputTextFlags_ReadOnly);
	}
}

UINT TileMapDetail::OnTextureSelected(DWORD_PTR _Selected)
{
	string* pStr = (string*)_Selected;
	wstring strTexKey = ToWString(*pStr);
	Ptr<CTexture> pTex = CAssetMgr::GetInst()->FindAsset<CTexture>(strTexKey);

	assert(nullptr != GetTarget() && nullptr != GetTarget()->TileMap());

	GetTarget()->TileMap()->SetAtlasTex(pTex);
	SetFocus();
	return 0;
}