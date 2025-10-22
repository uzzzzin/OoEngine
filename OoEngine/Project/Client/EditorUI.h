#pragma once

#include "ImGui/imgui.h"
#include "CImGuiMgr.h"

class EditorUI
{
private:
	string				m_Title;		// 이 변수로 Find를 진행
	const string		m_ID;

	EditorUI*			m_ParentUI;		// RootUI일 경우는 nullptr
	vector<EditorUI*>	m_vecChildUI;	// this가 포함하고 있는 자식UI들.
	
	ImVec2				m_vChildSize;	// 자식UI만 해당되는 본인의 사이즈.

	bool				m_Active;		// UI Active 여부
	bool				m_ShowSeparator;// 구분선 여부
	bool				m_Modal;		// 모달 여부

	bool				m_Menu;			// 메뉴바 여부, // 쓰는 쪽에서 BeginMenuBar를 추가해 메뉴 바를 추가해줘야 함
	bool				m_Move;			// 창 움직임 여부. true 일 때 움직임

	ImVec2				m_ModalSize;   // 모달 사이즈

public:
	// ParentUI == nullptr라면 RootUI
	bool IsRootUI() { return !m_ParentUI; }
	bool IsActive() { return m_Active; }
	bool IsModal() { return m_Modal; }

	void SetTitle(string _Title) { m_Title = _Title; }
	string GetTitle() { return m_Title; }

	void SetSize(ImVec2 _Size) { m_vChildSize = _Size; }
	bool SetActive(bool _Active); // 값 변경이 있으면 true
	void SetShowSeparator(bool _Show) { m_ShowSeparator = _Show; }
	void SetModal(bool _Modal) { m_Modal = _Modal; }
	void SetMenu(bool _Menu) { m_Menu = _Menu; }
	void SetMove(bool _Move) { m_Move = _Move; }

	void SetModalSize(ImVec2 _size) { m_ModalSize = _size; }

	EditorUI* GetParentUI() { return m_ParentUI; }
	const vector<EditorUI*>& GetChildUI() { return m_vecChildUI; }

	void AddChildUI(EditorUI* _ChildUI)
	{
		_ChildUI->m_ParentUI = this; // 자식의 부모를 본인으로 지정.
		m_vecChildUI.push_back(_ChildUI); // 자식UI에 인자UI를 등록함.
	}

	// 화면에 this를 포커싱하는 함수
	void SetFocus();

public:
	virtual void Activate() {} // EditorUI가 활성화 될 때 실행되는 함수
	virtual void DeActivate() {} // EditorUI가 비활성화 될 때 실행되는 함수

	virtual void tick();
	virtual void render_tick() = 0; // 자식 ImGui에서 채울 tick 부분

public:
	// ImGui는 Title에 ##이 붙으면 뒤에는 눈에 보이지 않도록 설정됨.
	// ID에는 ##을 붙이기로...
	EditorUI(const string& _Title, const string& _ID);
	virtual ~EditorUI();

};

