#include "pch.h"
#include "TreeUI.h"

// ======================
//!  TreeNode Class Func
// ======================

UINT TreeNode::g_ID = 0;

TreeNode::TreeNode()
	: m_Owner(nullptr)
	, m_Parent(nullptr)
	, m_Data(0)
	, m_bFrame(false)
	, m_bClicked(false)
{
	char buff[50] = {};
	_itoa_s(g_ID++, buff, 10);
	m_ID = buff;
}

TreeNode::TreeNode(const string& _Title, DWORD_PTR _Data)
	: m_Owner(nullptr)
	, m_Parent(nullptr)
	, m_Title(_Title)
	, m_Data(_Data)
	, m_bFrame(false)
	, m_bClicked(false)
{
	char buff[50] = {};
	_itoa_s(g_ID++, buff, 10);
	m_ID = buff;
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

	// Title에 ID를 붙임
	// - 같은 Title이라도 상관없음.
	// - Title이 없어도 상관없음. --> NONE이라 표시
	string pTitle = m_Title;
	if (m_Title.empty())
	{
		pTitle = string("(No Setting Title)") + "##" + m_ID; // 세팅된 이름이 없을 때
	}
	else
	{
		pTitle = m_Title + "##" + m_ID;
	}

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
		// Parent가 Drag 기능을 사용한다면
		if (true == m_Owner->m_bUseDrag)
		{
			// 항목을 선택해 Drag를 진행했다면
			if (ImGui::BeginDragDropSource())
			{
				// TreeUI에 this노드가 Drag중인 노드로 등록
				m_Owner->SetDragNode(this);
				
				// DragDrop 할 때 Payload데이터를 처리할 수 있도록 데이터를 세팅하는 것
				// 같은 페이로드 타입끼리 호환되도록 부모의 타이틀을 타입으로 지정 (ex.. Outliner, ContentUI)
				ImGui::SetDragDropPayload(m_Owner->GetParentUI()->GetTitle().c_str(), &m_Data, sizeof(DWORD_PTR));

				// DragDrop할 때 tooltip으로 현재 DragDrop중인 this를 알 수 있도록 함.
				ImGui::Text(m_Title.c_str());

				ImGui::EndDragDropSource();
			}
		}

		// Parent가 Drag&Drop 다 설정됨 == TreeUI 내부 DragDrop
		if ((true == m_Owner->m_bUseDrag) && (true == m_Owner->m_bUseDrop))
		{
			// 내부 Drag&Drop 발생
			if (ImGui::BeginDragDropTarget())
			{
				// 본인과 같은 타이틀을 가진 내용만 Drop된 걸로 인정한다.
				const ImGuiPayload* payload = ImGui::AcceptDragDropPayload(m_Owner->GetParentUI()->GetTitle().c_str());

				// Drop이 되어야 payload가 채워짐.
				if (nullptr != payload)
				{
					// this가 드랍되어진 노드라는 걸 TreeUI에 등록
					m_Owner->SetDropNode(this);
				}
				ImGui::EndDragDropTarget();
			}
		}

		// 해당 노드 위에서 마우스 클릭 해제가 발생하면 해당 노드를 선택된 상태로 변경
		if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Left))
		{
			// 프레임 노드는 클릭해도 무의미하게 (선택 개념 없앰)
			if(false == m_bFrame)
				m_Owner->SetClickedNode(this);
		}

		if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right))
		{
			// 프레임 노드는 클릭해도 무의미하게 (선택 개념 없앰)
			if (false == m_bFrame)
				m_Owner->SetRightClickedNode(this);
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
	, m_DragNode(nullptr)
	, m_DropNode(nullptr)
	, m_bUseDrag(false)
	, m_bUseDrop(false)
	, m_SelectedInst(nullptr)
	, m_SelectedDelegate(nullptr)
	, m_DragDropInst(nullptr)
	, m_DragDropDelegate(nullptr)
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

	if ((nullptr != m_DragNode) && (nullptr != m_DropNode || ImGui::IsMouseReleased(ImGuiMouseButton_Left)))
	{
		if((nullptr != m_DragDropInst) && (nullptr != m_DragDropDelegate))
		{
			(m_DragDropInst->*m_DragDropDelegate)((DWORD_PTR)m_DragNode, (DWORD_PTR)m_DropNode);
		}

		m_DragNode = nullptr;
		m_DropNode = nullptr;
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

void TreeUI::SetRightClickedNode(TreeNode* _Node)
{
	// 이전에 클릭된 노드는 다시 선택해제 상태로..
	if (nullptr != m_ClickedNode)
		m_ClickedNode->m_bClicked = false;

	m_ClickedNode = _Node;

	if (nullptr != _Node)
	{
		m_ClickedNode->m_bClicked = true;

		// 등록되어 있는 Delegate 호출
		if (nullptr != m_RightSelectedDelegate || nullptr != m_RightSelectedInst)
		{
			(m_RightSelectedInst->*m_RightSelectedDelegate)((DWORD_PTR)m_ClickedNode);
		}
	}
}
