#include "pch.h"
#include "OutlinerUI.h"
#include "TreeUI.h"
#include "Inspector.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CTaskMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/CTransform.h>

#include "CEditorMgr.h"

OutlinerUI::OutlinerUI()
	: EditorUI("Outliner", "##Outliner")
	, m_bRightClickedPopup(false)
{
	// 자식 TreeUI 생성
	m_Tree = new TreeUI("OutlinerTree");
	m_Tree->SetShowRoot(false);
	AddChildUI(m_Tree);

	// 항목 선택했을 때 동작할 Delegate 등록
	m_Tree->RegisterSelectDelegate(this,(UI_DELEGATE_PARAM1)&OutlinerUI::SelectGO);

	// 우클릭으로 항목 선택했을 때 동작할 Delegate 등록
	m_Tree->RegisterRightSelectDelegate(this,(UI_DELEGATE_PARAM1)&OutlinerUI::OnRightClickedFunc);

	// Drag & Drop 기능 On
	m_Tree->SetUseDrag(true);
	m_Tree->SetUseDrop(true);

	// DragDrop 발생 시 동작할 Delegate 등록
	m_Tree->RegisterDragDropDelegate(this, (UI_DELEGATE_PARAM2)&OutlinerUI::DragDropFunc);

	// TreeUI에 들어갈 Asset Contents 채우기
	UpdateGO();
}

OutlinerUI::~OutlinerUI()
{
}

void OutlinerUI::render_tick()
{
	// GO 관련 변경 이벤트가 있었다면 Outliner 갱신.
	if (true == CTaskMgr::GetInst()->IsObjectEvent())
	{
		UpdateGO();
	}

	if (ImGui::BeginPopup("RightClickedPopup"))
	{
		if (ImGui::BeginMenu(u8"삭제"))
		{
			if (ImGui::Button(u8"이 버튼 누르면 진짜 삭제"))
			{
				DeleteGO(); // GO 삭제

				m_bRightClickedPopup = false;
				ImGui::CloseCurrentPopup();
			}
			//if (ImGui::MenuItem(u8"진짜 삭제"))
			//{
			//	DeleteGO(); // GO 삭제

			//	m_bRightClickedPopup = false;
			//	ImGui::CloseCurrentPopup();
			//}

			ImGui::EndMenu();
		}

		if (ImGui::MenuItem(u8"프리팹 생성"))
		{
			CreatePrefab(); // Prefab 생성

			m_bRightClickedPopup = false;
			ImGui::CloseCurrentPopup();
		}

		ImGui::Separator();

		if (ImGui::BeginMenu(u8"이름 재설정"))
		{
			RenameGO(); // 이름 변경

			ImGui::EndMenu();
		}

		ImGui::Separator();

		if (ImGui::MenuItem(u8"팝업 닫기"))
		{
			m_bRightClickedPopup = false;
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}

	// 우클릭 팝업 ON/OFF
	if (true == m_bRightClickedPopup)
		ImGui::OpenPopup("RightClickedPopup");
}

void OutlinerUI::UpdateGO()
{
	// Tree 내용을 삭제
	m_Tree->Clear();

	// Dummy용 RootNode 추가
	TreeNode* pRootNode = m_Tree->AddTreeNode(nullptr, "DummyRoot");
	m_Tree->SetShowRoot(false);

	// 현재 레벨을 알아내고,
	CLevel* pCurLevel = CUR_LEVEL;
	
	if (nullptr == pCurLevel)
		return;

	for (UINT i = 0; i < LAYER_MAX; ++i)
	{
		CLayer* pLayer = pCurLevel->GetLayer(i);
		const vector<CGameObject*>& vecParent = pLayer->GetParentObjects();

		for (int i = 0; i < vecParent.size(); ++i)
		{
			if(false == vecParent[i]->IsDead()) // Dead 상태가 아닐 때만..
				AddGOToTree(pRootNode, vecParent[i]);
		}
	}
}

void OutlinerUI::AddGOToTree(TreeNode* _ParentNode, CGameObject* _GO)
{
	TreeNode* pNode = m_Tree->AddTreeNode(_ParentNode, ToString(_GO->GetName()), (DWORD_PTR)_GO);

	// 만약 인자로 들어온 GO가 자식을 보유하고 있다면..
	const vector<CGameObject*>& vecChildren = _GO->GetChildren();

	// 만들어진 자식GO를 부모GO로 하여 자식GO들을 추가한다. (재귀)
	for (int i = 0; i < vecChildren.size(); ++i)
	{
		AddGOToTree(pNode, vecChildren[i]);
	}
}

void OutlinerUI::CreatePrefab()
{
	TreeNode* pNode = m_Tree->GetClickedNode();

	if (pNode)
	{
		//CGameObject* pSelectedObj = (CGameObject*)pNode->GetData();
		Inspector* inspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
		CGameObject* pSelectedObj = inspector->GetTargetGO();
		
		// 프리팹 생성
		Ptr<CPrefab> pNewPrefab = new CPrefab(pSelectedObj->Clone());
		
		// 경로 설정
		wstring path = CPathMgr::GetContentPath();
		path += L"prefab\\" + pSelectedObj->GetName() + L".pref";
		
		// 프리팹 파일로 저장
		pNewPrefab->Save(path);

		// 애셋화
		CAssetMgr::GetInst()->AddAsset<CPrefab>(CPathMgr::GetRelativePath(path), pNewPrefab); // 애셋으로 추가
	}
}

void OutlinerUI::RenameGO()
{
	TreeNode* pNode = m_Tree->GetClickedNode();

	if (pNode)
	{
		static char str[256]{};

		ImGui::Text("Name "); ImGui::SameLine();
		ImGui::InputText("##GORename", str, sizeof(str));
		ImGui::SameLine();
		if(ImGui::Button(u8"재설정"))
		{
			// 해당 타겟 이름 변경!!
			Inspector* inspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
			inspector->GetTargetGO()->SetName(ToWString(string(str)));

			m_bRightClickedPopup = false;
			ImGui::CloseCurrentPopup();
		}

		UpdateGO();
	}
}

void OutlinerUI::DeleteGO()
{
	TreeNode* pNode = m_Tree->GetClickedNode();

	if (pNode)
	{
		Inspector* inspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
		GamePlayStatic::DestroyGameObject(inspector->GetTargetGO());

		UpdateGO();
	}
}

UINT OutlinerUI::SelectGO(DWORD_PTR _Data)
{
	// 인자로 들어온 노드의 데이터가 현재 선택된 GO
	TreeNode* pSelectedNode = (TreeNode*)_Data;
	CGameObject* pSelectedGO = (CGameObject*)pSelectedNode->GetData();

	// 현재 선택된 GO를 Inspector가 타겟으로 삼음.
	Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
	pInspector->SetTargetGO(pSelectedGO);

	// 선택한 GO의 위치를 중심으로 EditorCam의 포커싱을 옮긴다.
	Vec3 selectedGOPos = pSelectedGO->Transform()->GetRelativePos();
	Vec3 editorCamPos = CEditorMgr::GetInst()->GetEditorGO(EDITOR_CAM)->Transform()->GetRelativePos();

	CEditorMgr::GetInst()->GetEditorGO(EDITOR_CAM)->Transform()->SetRelativePos(Vec3(selectedGOPos.x, selectedGOPos.y, editorCamPos.z));

	return 0;
}

UINT OutlinerUI::OnRightClickedFunc(DWORD_PTR _Data)
{
	// 인자로 들어온 노드의 데이터가 현재 선택된 GO
	TreeNode* pSelectedNode = (TreeNode*)_Data;
	CGameObject* pSelectedGO = (CGameObject*)pSelectedNode->GetData();

	// 현재 선택된 GO를 Inspector가 타겟으로 삼음.
	Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
	pInspector->SetTargetGO(pSelectedGO);

	// 우클릭 팝업을 열겠습니다
	m_bRightClickedPopup = true;

	return 0;
}

UINT OutlinerUI::DragDropFunc(DWORD_PTR _DragNode, DWORD_PTR _DropNode)
{
	TreeNode* pDragNode = (TreeNode*)_DragNode;
	TreeNode* pDropNode = (TreeNode*)_DropNode;

	CGameObject* pDragGO = (CGameObject*)pDragNode->GetData();
	CGameObject* pDropGO = pDropNode ? (CGameObject*)pDropNode->GetData() : nullptr;


	// 드래그된 GO가 드랍될 GO의 조상이라면 예외처리. 자식으로 못 들어감.
	if (nullptr != pDropGO && true == pDropGO->IsAncestor(pDragGO))
		return 0;

	// 자식으로 들어감
	if (nullptr != pDropGO)
	{
		// ImGUi->Tick이 제일 마지막 과정이기 때문에 Task등록으로 처리하지 않음.
		// (TaskMgr 거치지 않고 바로 등록)
		pDropGO->AddChild(pDragGO);
	}
	// 최상위 부모가 됨
	else
	{
		// 부모를 끊고 본인이 최상위가 됨.
		int LayerIdx = pDragGO->DisconnectWithParent();

		// 원래 부모가 없었다
		if (LayerIdx == -1)
			return 0;

		CLevel* pCurLevel = CUR_LEVEL;
		pCurLevel->AddObject(pDragGO, LayerIdx, false);
	}

	// GO 계층구조가 변경되었기 때문에 Outliner Update
	UpdateGO();
	return 0;
}
