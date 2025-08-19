#include "pch.h"
#include "MeshRenderUI.h"

#include <Engine/CAssetMgr.h>
#include <Engine/CMeshRender.h>

#include "CImGuiMgr.h"
#include "ListUI.h"

MeshRenderUI::MeshRenderUI()
	: ComponentUI("MeshRender", "##MeshRenderUI", COMPONENT_TYPE::MESHRENDER)
{
}

MeshRenderUI::~MeshRenderUI()
{
}

void MeshRenderUI::render_tick()
{
	// Component 타이틀 출력
	DrawComponentTitle();

	CMeshRender* pMeshRender = GetTarget()->MeshRender();

	Ptr<CMesh> pMesh = pMeshRender->GetMesh();
	Ptr<CMaterial> pMtrl = pMeshRender->GetMaterial();

	string strMeshKey;
	if (nullptr != pMesh)
	{
		strMeshKey = string(pMesh->GetKey().begin(), pMesh->GetKey().end());
	}
	ImGui::Text("Mesh      ");
	ImGui::SameLine();
	ImGui::InputText("##MeshName", (char*)strMeshKey.c_str(), strMeshKey.capacity(), ImGuiInputTextFlags_ReadOnly); // InputTextFlag는 조합 가능
	ImGui::SameLine();
	if (ImGui::Button("##MeshButton", ImVec2(17, 17)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");
		
		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			pListUI->SetActive(true);
		}
	}


	string strMtrlKey;
	if (nullptr != pMtrl)
	{
		strMtrlKey = string(pMtrl->GetKey().begin(), pMtrl->GetKey().end());
	}	
	ImGui::Text("Material  ");
	ImGui::SameLine();
	ImGui::InputText("##MaterialName", (char*)strMtrlKey.c_str(), strMtrlKey.capacity(), ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();
	if(ImGui::Button("##MaterialButton", ImVec2(17, 17)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			pListUI->SetActive(true);
		}
	}
}