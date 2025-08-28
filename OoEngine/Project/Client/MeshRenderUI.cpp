#include "pch.h"
#include "MeshRenderUI.h"

#include <Engine/CAssetMgr.h>
#include <Engine/CMeshRender.h>

#include "CImGuiMgr.h"
#include "ListUI.h"

MeshRenderUI::MeshRenderUI()
	: ComponentUI("MeshRender", "##MeshRenderUI", COMPONENT_TYPE::MESHRENDER)
	, startOffset(100)
	, nextItemWidth(140)
{
}

MeshRenderUI::~MeshRenderUI()
{
}

void MeshRenderUI::render_tick()
{
	CMeshRender* pMeshRender = GetTarget()->MeshRender();

	Ptr<CMesh> pMesh = pMeshRender->GetMesh();
	Ptr<CMaterial> pMtrl = pMeshRender->GetMaterial();

	string strMeshKey;
	if (nullptr != pMesh)
	{
		strMeshKey = string(pMesh->GetKey().begin(), pMesh->GetKey().end());
	}
	ImGui::Text("Mesh");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::InputText("##MeshName", (char*)strMeshKey.c_str(), strMeshKey.capacity(), ImGuiInputTextFlags_ReadOnly); // InputTextFlag는 조합 가능
	ImGui::SameLine();
	if (ImGui::Button("##MeshButton", ImVec2(17, 17)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");
		//if (true == pListUI->IsActive()) // 버튼 또 누르면 꺼야지
		//{
		//	pListUI->SetActive(false);
		//}


		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if(true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);

				vector<string> vecTitles;
				CAssetMgr::GetInst()->GetAssetNames(ASSET_TYPE::MESH, vecTitles);
				pListUI->AddItem(vecTitles);
				pListUI->RegisterDBClickDelegate(this, (UI_DELEGATE_PARAM1)&MeshRenderUI::OnMeshSelected);
			}
			else 
			{
				// true라 열려있는데 버튼 또 누른 상태 --> ListUI 비활성화
				pListUI->SetActive(false);
			}
		}
	}

	string strMtrlKey;
	if (nullptr != pMtrl)
	{
		strMtrlKey = string(pMtrl->GetKey().begin(), pMtrl->GetKey().end());
	}	
	ImGui::Text("Material");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::InputText("##MaterialName", (char*)strMtrlKey.c_str(), strMtrlKey.capacity(), ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();
	if(ImGui::Button("##MaterialButton", ImVec2(17, 17)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if(true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);

				vector<string> vecTitles;
				CAssetMgr::GetInst()->GetAssetNames(ASSET_TYPE::MATERIAL, vecTitles);
				pListUI->AddItem(vecTitles);
				pListUI->RegisterDBClickDelegate(this, (UI_DELEGATE_PARAM1)&MeshRenderUI::OnMaterialSelected);
			}
			else
			{
				pListUI->SetActive(false);
			}
		}
	}
}

UINT MeshRenderUI::OnMaterialSelected(DWORD_PTR _Selected)
{
	string* pStr = (string*)_Selected;
	wstring strMtrlKey = ToWString(*pStr);
	Ptr<CMaterial> pMtrl = CAssetMgr::GetInst()->FindAsset<CMaterial>(strMtrlKey);

	assert(nullptr != GetTarget() && nullptr != pMtrl);

	GetTarget()->GetRenderComponent()->SetMaterial(pMtrl);
	SetFocus();
	return 0;
}

UINT MeshRenderUI::OnMeshSelected(DWORD_PTR _Selected)
{
	string* pStr = (string*)_Selected;
	wstring strMeshKey = ToWString(*pStr);
	Ptr<CMesh> pMesh = CAssetMgr::GetInst()->FindAsset<CMesh>(strMeshKey);

	assert(nullptr != GetTarget() && nullptr != pMesh);

	GetTarget()->GetRenderComponent()->SetMesh(pMesh);
	SetFocus();
	return 0;
}
