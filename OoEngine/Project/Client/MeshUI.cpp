#include "pch.h"
#include "MeshUI.h"

#include <Engine/CMesh.h>

MeshUI::MeshUI()
	:AssetUI("MeshUI", "##MeshUI", ASSET_TYPE::MESH)
	, startOffset(120)
{
}

MeshUI::~MeshUI()
{
}

void MeshUI::render_tick()
{
	Ptr<CMesh> pMesh = dynamic_cast<CMesh*>(GetTarget().Get());
	assert(pMesh.Get());

	string strName = ToString(pMesh->GetKey());
	ImGui::Text("Mesh Name");
	ImGui::SameLine(120);
	ImGui::SetNextItemWidth(160);
	ImGui::InputText("##MeshNameMeshUI", (char*)strName.c_str(), strName.capacity(), ImGuiInputTextFlags_ReadOnly);

	int VtxCount = pMesh->GetVtxCount();
	ImGui::Text("Vertex Count");
	ImGui::SameLine(120);
	ImGui::SetNextItemWidth(160);
	ImGui::InputInt("##VtxCountMeshUI", &VtxCount, 0, 100, ImGuiInputTextFlags_ReadOnly);

	int IdxCount = pMesh->GetIdxCount();
	ImGui::Text("Index Count");
	ImGui::SameLine(120);
	ImGui::SetNextItemWidth(160);
	ImGui::InputInt("##IdxCountMeshUI", &IdxCount, 0, 100, ImGuiInputTextFlags_ReadOnly);
}