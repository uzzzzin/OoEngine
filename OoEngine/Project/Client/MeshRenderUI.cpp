#include "pch.h"
#include "MeshRenderUI.h"

#include <Engine/CAssetMgr.h>
#include <Engine/CMeshRender.h>

#include "CImGuiMgr.h"
#include "ListUI.h"
#include "DynamicMtrlSetting.h"

MeshRenderUI::MeshRenderUI()
	: ComponentUI("MeshRender", "##MeshRenderUI", COMPONENT_TYPE::MESHRENDER)
	, startOffset(100)
	, nextItemWidth(140)
	, WindowFullSizeX(0)
{
}

MeshRenderUI::~MeshRenderUI()
{
}

void MeshRenderUI::render_tick()
{
	WindowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
	CMeshRender* pMeshRender = GetTarget()->MeshRender();

	Ptr<CMesh> pMesh = pMeshRender->GetMesh();
	Ptr<CMaterial> pMtrl = pMeshRender->GetMaterial();

	// Mesh, Material 세팅 =============================================================================

	string strMeshKey;
	if (nullptr != pMesh)
	{
		strMeshKey = string(pMesh->GetKey().begin(), pMesh->GetKey().end());
	}
	ImGui::Text("Mesh");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset - 26);
	ImGui::InputText("##MeshName", (char*)strMeshKey.c_str(), strMeshKey.capacity(), ImGuiInputTextFlags_ReadOnly); // InputTextFlag는 조합 가능
	
	// 무언가 Drag해서 들어온 항목이 this에 Drop되었을 때
	if (ImGui::BeginDragDropTarget())
	{
		// ContentUI의 것만 Drop된 걸로 인정한다.
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		// Drop이 되어야 payload가 채워짐.
		if (nullptr != payload)
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::MESH == pAsset->GetType()) // Mesh만 세팅으로 들어올 수 있음.
			{
				pMeshRender->SetMesh((CMesh*)pAsset.Get());
			}
		}
		ImGui::EndDragDropTarget();
	}

	//! Button - Mesh 리스트 열기
	ImGui::SameLine();
	if (ImGui::Button("##MeshButton", ImVec2(17, 17)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if(true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);
				pListUI->SetModalSize(ImVec2(400, 500));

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
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset - 26);
	ImGui::InputText("##MaterialName", (char*)strMtrlKey.c_str(), strMtrlKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	// 무언가 Drag해서 들어온 항목이 this에 Drop되었을 때
	if (ImGui::BeginDragDropTarget())
	{
		// ContentUI의 것만 Drop된 걸로 인정한다.
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		// Drop이 되어야 payload가 채워짐.
		if (nullptr != payload)
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::MATERIAL == pAsset->GetType())
			{
				pMeshRender->SetMaterial((CMaterial*)pAsset.Get());
			}
		}
		ImGui::EndDragDropTarget();
	}

	//! Button - Material 리스트 열기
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
				pListUI->SetModalSize(ImVec2(400, 500));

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

	// Dynamic Material 기본값 세팅 =============================================================================
	
	DynamicMtrlSetting* pSettingPopup = CImGuiMgr::GetInst()->FindEditorUI<DynamicMtrlSetting>("DynamicMtrlSetting");
	//! Button - Dynamic Material 기본값 세팅창 열기
	if (ImGui::Button(u8"Dynamic Material 기본값 세팅창 열기", ImVec2(WindowFullSizeX - 8, 30)))
	{
		pSettingPopup->SetActive(true);
		pSettingPopup->SetTargetGO(GetTarget());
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
