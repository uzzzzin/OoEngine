#include "pch.h"
#include "ContentUI.h"

#include <Engine/CAssetMgr.h>

#include "TreeUI.h"
#include "Inspector.h"


ContentUI::ContentUI()
	: EditorUI("Content", "##Content")
{
	// 자식 TreeUI 생성
	m_Tree = new TreeUI("ContentTree");
	m_Tree->SetShowRoot(false);
	m_Tree->SetShowFileName(true);
	AddChildUI(m_Tree);

	// 항목 선택했을 떄 동작할 Delegate 등록
	m_Tree->RegisterSelectDelegate(this, (UI_DELEGATE_PARAM1)&ContentUI::SelectAsset);

	// ContentUI Drag 기능 ON
	m_Tree->SetUseDrag(true);

	// TreeUI에 들어갈 Asset Contents 채우기
	UpdateContent();
}

ContentUI::~ContentUI()
{
}

void ContentUI::render_tick()
{
	if (true == CAssetMgr::GetInst()->IsAssetChanged())
	{
		UpdateContent();
	}
}

void ContentUI::UpdateContent()
{
	// Tree 내용을 삭제
	m_Tree->Clear();

	// Dummy용 RootNode 추가
	TreeNode* pRootNode = m_Tree->AddTreeNode(nullptr, "DummyRoot");
	m_Tree->SetShowRoot(false);

	// AssetMgr로 부터 Asset 정보를 받아와 트리에 반영시킴.
	for (UINT i = 0; i < (UINT)ASSET_TYPE::END; ++i)
	{
		// 1. Asset Type 별로, 카테고리처럼 보일 노드를 만든다.
		TreeNode* pCategoryNode = m_Tree->AddTreeNode(pRootNode, ASSET_TYPE_STRING[i]);
		pCategoryNode->SetFrameFlag(true);

		// 2. 해당 카테고리에 들어갈 애셋들을 불러와 넣어준다.
		const map<wstring, Ptr<CAsset>>& mapAsset = CAssetMgr::GetInst()->GetAssets((ASSET_TYPE)i);
		for (const auto& pair : mapAsset)
		{
			m_Tree->AddTreeNode(pCategoryNode, ToString(pair.first).c_str(), (DWORD_PTR)pair.second.Get());
		}
	}
}

UINT ContentUI::SelectAsset(DWORD_PTR _Data)
{
	// 인자로 들어온 노드의 Data는 애셋임.
	TreeNode* pSelectedNode = (TreeNode*)_Data;
	Ptr<CAsset> pSelectedAsset = (CAsset*)pSelectedNode->GetData();
	
	// 선택된 애셋을 인스펙터의 현재 타겟 애셋으로 등록
	Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
	pInspector->SetTargetAsset(pSelectedAsset);

	return 0;
}
