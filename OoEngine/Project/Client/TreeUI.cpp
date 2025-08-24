#include "pch.h"
#include "TreeUI.h"

// ======================
//!  TreeNode Class Func
// ======================
TreeNode::TreeNode()
	: m_Owner(nullptr)
	, m_Parent(nullptr)
	, m_Data(0)
	, m_bFrame(false)
	, m_bClicked(false)
{
}

TreeNode::TreeNode(const string& _Title, DWORD_PTR _Data)
	: m_Owner(nullptr)
	, m_Parent(nullptr)
	, m_Title(_Title)
	, m_Data(_Data)
	, m_bFrame(false)
	, m_bClicked(false)
{
}

TreeNode::~TreeNode()
{
	Delete_Vec(m_vecChildNode);
}

void TreeNode::render_tick()
{
	UINT Flags = 0;
	// 계층구조 Line 그리는 Flag
	Flags |= ImGuiTreeNodeFlags_DrawLinesFull;

	// 프레임 켜는 Flag
	if (m_bFrame)
		Flags |= ImGuiTreeNodeFlags_Framed;

	// Leaf 노드일 때 펼침 표시 없애는 Flag
	if (true == m_vecChildNode.empty())
	{
		Flags |= ImGuiTreeNodeFlags_Leaf;
	}

	// 클릭된 노드라면
	if (true == m_bClicked)
	{
		Flags |= ImGuiTreeNodeFlags_Selected;
	}

	string pTitle = m_Title;
	// 담는 게 파일이었을 때
	// 앞에 키값이나 경로가 붙어있다면 떼어주는 작업(파일명만 보이도록)
	if(true == m_Owner->m_ShowFileName)
	{
		char buffer[256] = {};
		char ext[256] = {};
		_splitpath_s(pTitle.c_str(), 0, 0, 0, 0, buffer, 256, ext, 256);
		pTitle = buffer;
		pTitle += ext;
	}

	// 트리 노드 열기
	if (ImGui::TreeNodeEx(pTitle.c_str(), Flags))
	{
		// 해당 노드 위에서 마우스 클릭 해제가 발생하면 해당 노드를 선택된 상태로 변경
		if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Left))
		{
			// 프레임 노드는 클릭해도 무의미하게 (선택 개념 없앰)
			if(false == m_bFrame)
				m_Owner->SetClickedNode(this);
		}

		// 재귀로 자식 노드 열고 닫기
		for (int i = 0; i < m_vecChildNode.size(); ++i)
		{
			m_vecChildNode[i]->render_tick();
		}

		ImGui::TreePop();
	}
}

// =====================
//!  TreeUI Class Func
// =====================

TreeUI::TreeUI(const string& _Title)
	: EditorUI(_Title, "##Tree")
	, m_RootNode(nullptr)
	, m_bShowRoot(true)
	, m_ShowFileName(false)
	, m_ClickedNode(nullptr)
{
}

TreeUI::~TreeUI()
{
	if (nullptr != m_RootNode)
	{
		delete m_RootNode;
	}
}

void TreeUI::render_tick()
{
	if (nullptr == m_RootNode)
		return;

	if(true == m_bShowRoot)
	{
		m_RootNode->render_tick();
	}
	else
	{
		// RootNode의 Tree를 벗겨버림
		const vector<TreeNode*>& vecChildNode = m_RootNode->GetChildNode();

		for (int i = 0; i < vecChildNode.size(); ++i)
		{
			vecChildNode[i]->render_tick();
		}
	}
}

TreeNode* TreeUI::AddTreeNode(TreeNode* _ParentNode, const string& _NodeTitle, DWORD_PTR _Data)
{
	TreeNode* pNewNode = new TreeNode(_NodeTitle, _Data);
	pNewNode->m_Owner = this;

	// 만들어질 노드가 부모가 없기 때문에 RootNode가 됨.
	// 하지만 현재 UI에 RootNode가 존재하면 assert
	if (nullptr == _ParentNode)
	{
		assert(!m_RootNode);
		m_RootNode = pNewNode;
	}
	else // 자식 노드로 Add되는 경우
	{
		_ParentNode->AddChildNode(pNewNode);
	}

	return pNewNode;
}


void TreeUI::SetClickedNode(TreeNode* _Node)
{
	// 이전에 클릭된 노드는 다시 선택해제 상태로..
	if (nullptr != m_ClickedNode)
		m_ClickedNode->m_bClicked = false;

	m_ClickedNode = _Node;

	if (nullptr != _Node)
	{
		m_ClickedNode->m_bClicked = true;

		// 등록되어 있는 Delegate 호출
		if (nullptr != m_SelectedDelegate || nullptr != m_SelectedInst)
		{
			(m_SelectedInst->*m_SelectedDelegate)((DWORD_PTR)m_ClickedNode);
		}
	}
}