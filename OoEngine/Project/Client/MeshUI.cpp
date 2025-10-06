#include "pch.h"
#include "MeshUI.h"

#include <Engine/CMesh.h>

MeshUI::MeshUI()
	:AssetUI("MeshUI", "##MeshUI", ASSET_TYPE::MESH)
	, startOffset(120)
	, windowFullSizeX(0)
{
}

MeshUI::~MeshUI()
{
}

void MeshUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	Ptr<CMesh> pMesh = dynamic_cast<CMesh*>(GetTarget().Get());
	assert(pMesh.Get());

	string strName = ToString(pMesh->GetKey());
	ImGui::Text("Mesh Name");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputText("##MeshNameMeshUI", (char*)strName.c_str(), strName.capacity(), ImGuiInputTextFlags_ReadOnly);

	int VtxCount = pMesh->GetVtxCount();
	ImGui::Text("Vertex Count");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputInt("##VtxCountMeshUI", &VtxCount, 0, 100, ImGuiInputTextFlags_ReadOnly);

	int IdxCount = pMesh->GetIdxCount();
	ImGui::Text("Index Count");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputInt("##IdxCountMeshUI", &IdxCount, 0, 100, ImGuiInputTextFlags_ReadOnly);
}