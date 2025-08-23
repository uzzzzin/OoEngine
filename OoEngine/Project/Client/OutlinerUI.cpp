#include "pch.h"
#include "OutlinerUI.h"

#include "TreeUI.h"
#include <Engine/CLevelMgr.h>
#include <Engine/CTaskMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>

OutlinerUI::OutlinerUI()
	: EditorUI("Outliner", "##Outliner")
{
	// 자식 TreeUI 생성
	m_Tree = new TreeUI("OutlinerTree");
	m_Tree->SetShowRoot(false);
	AddChildUI(m_Tree);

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