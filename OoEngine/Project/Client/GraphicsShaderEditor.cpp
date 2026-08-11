#include "pch.h"
#include "GraphicsShaderEditor.h"

GraphicsShaderEditor::GraphicsShaderEditor()
	: EditorUI("GraphicsShaderEditor", "##GraphicsShaderEditor")
	, m_targetGS(nullptr)
	, startOffset(220)
	, nextItemWidth(200)
	, WindowFullSizeX(0)
	, m_EditorMode(GraphicsShaderEditorMode::NONE)
{
}

GraphicsShaderEditor::~GraphicsShaderEditor()
{
}

void GraphicsShaderEditor::render_tick()
{
	if(ImGui::BeginMenuBar())
	{
		ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.f));
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.9f, 0.3f, 0.3f, 1.f));
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.7f, 0.1f, 0.1f, 1.f));

		//ImGui::SetCursorScreenPos(ImVec2(ImGui::GetWindowSize().x / 2, ImGui::GetWindowPos().y));

		if (GraphicsShaderEditorMode::EDIT == m_EditorMode)
		{
			if (ImGui::Button("Recompile & Save"))
			{
				ReCompile();
			}
		}
		else if (GraphicsShaderEditorMode::CREATE == m_EditorMode)
		{
			if (ImGui::Button("Create & Save"))
			{
				CreateAndSave();
			}
		}

		ImGui::PopStyleColor(3);
		ImGui::EndMenuBar();
		
	}

	if (nullptr == m_targetGS )
	{
		ImVec2 firstPos = ImGui::GetCursorScreenPos(); // 현재 윈도우의 첫 커서 위치
		ImVec2 drop_size = ImGui::GetContentRegionAvail(); // 창 전체 크기

		// ====== GraphicsShader Drag/Drop 받기 =======
		// 보이지 않는 버튼으로 드롭 영역 생성
		ImGui::SetNextItemAllowOverlap();  // 다른 요소들에 겹칠 수 있음.
		ImGui::InvisibleButton("##drop_full", drop_size);
		DragDropGraphicsShader();
		// 드롭 영역 버튼으로 변경된 커서를 맨 첨 원위치로 복구 후, 이 위에 실제 UI를 그림.
		ImGui::SetCursorScreenPos(firstPos);
		// ===========================================

		if (ImGui::Button(u8"Click New Graphics Shader!\n  or\nDrag & Drop Graphics Shader!", drop_size))
		{
			m_targetGS = new CGraphicsShader;
			m_EditorMode = GraphicsShaderEditorMode::CREATE;
			SetTarget(m_targetGS);
		}
	}
	else
	{
		WindowFullSizeX = ImGui::GetWindowSize().x - 6; // (6은 오프셋)

		if(GraphicsShaderEditorMode::EDIT == m_EditorMode)
			EditGraphicsShaderUI();

		else if (GraphicsShaderEditorMode::CREATE == m_EditorMode)
			CreateGraphicsShaderUI();

	}
}

void GraphicsShaderEditor::DeActivate()
{
	m_targetGS = nullptr;

	m_Editor_Key.clear();
	m_Editor_ShaderDataPath.clear();
	ZeroMemory(m_Editor_KeyBuffer, sizeof(m_Editor_KeyBuffer));

	// 기존 Graphics Shader 값들 가져옴
	m_Editor_VSFileName.clear();
	m_Editor_HSFileName.clear();
	m_Editor_DSFileName.clear();
	m_Editor_GSFileName.clear();
	m_Editor_PSFileName.clear();

	m_Editor_VSFunc.clear();
	m_Editor_HSFunc.clear();
	m_Editor_DSFunc.clear();
	m_Editor_GSFunc.clear();
	m_Editor_PSFunc.clear();

	m_Editor_RSType = RS_TYPE::CULL_BACK;
	m_Editor_DSType = DS_TYPE::LESS;
	m_Editor_BSType = BS_TYPE::DEFAULT;

	m_Editor_Domain = SHADER_DOMAIN::DOMAIN_OPAQUE;

	m_EditorMode = GraphicsShaderEditorMode::NONE;
}

void GraphicsShaderEditor::LoadGraphicsShader()
{
	// Name
	// Vertex Shader 파일, 함수명
	// pixel Shader 파일, 함수명
	// Topology
	// Rasterize Type
	// Depth Stencil Type
	// Blend State Type
	// Shader Domain Type
}

void GraphicsShaderEditor::CreateGraphicsShaderUI()
{
	//! Key
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	//string strKey = ToString(m_targetGS->GetKey());

	if (ImGui::InputText("##GraphicsShaderEditorName", m_Editor_KeyBuffer, sizeof(m_Editor_KeyBuffer)))
	{
		m_Editor_Key = m_Editor_KeyBuffer;
		m_Editor_ShaderDataPath = "shaderData\\" + m_Editor_Key + ".shaderdata";
	}

	//! Shader Data Path
	ImGui::Text("ShaderData");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	//string strShaderData = ToString(m_targetGS->GetRelativeShaderDataPath());
	ImGui::InputText("##GraphicsShaderEditorShaderData", (char*)m_Editor_ShaderDataPath.c_str(), m_Editor_ShaderDataPath.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	// HLSL 파일명 저장하는 벡터 만들어서 파일명들 채워넣기
	std::filesystem::path filePath = CPathMgr::GetContentPath(); // HLSL 파일이 든 경로로 이동
	filePath = filePath / ".." / ".." / "Project" / "Engine";
	filePath = filePath.lexically_normal();

	vector<string> hlslFilePaths; // HLSL 파일만 찾아서 벡터에 저장
	for (const auto& _filePath : std::filesystem::directory_iterator(filePath))
	{
		if (".hlsl" == _filePath.path().extension().string())
			hlslFilePaths.push_back(_filePath.path().filename().string());
	}

	//! VS FileName	
	ImGui::Text("Vertex Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// VS Filename ComboBox
	static int curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	static char filter[256] = ""; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorVSFilesComboBox", m_Editor_VSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorVSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_VSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! VS Entry Func
	ImGui::Text("Vertex Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorVSFileFunc", (char*)m_Editor_VSFunc.c_str(), m_Editor_VSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! HS FileName	
	ImGui::Text("Hull Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorHSFilesComboBox", m_Editor_HSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorHSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_HSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! HS Entry Func
	ImGui::Text("Hull Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorHSFileFunc", (char*)m_Editor_HSFunc.c_str(), m_Editor_HSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! DS FileName	
	ImGui::Text("Domain Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorDSFilesComboBox", m_Editor_DSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorDSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_DSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! DS Entry Func
	ImGui::Text("Domain Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorDSFileFunc", (char*)m_Editor_DSFunc.c_str(), m_Editor_DSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! GS FileName	
	ImGui::Text("Geometry Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorGSFilesComboBox", m_Editor_GSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorGSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_GSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! GS Entry Func
	ImGui::Text("Geometry Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorGSFileFunc", (char*)m_Editor_GSFunc.c_str(), m_Editor_GSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! PS FileName	
	ImGui::Text("Pixel Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorPSFilesComboBox", m_Editor_PSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorPSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_PSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! PS Entry Func
	ImGui::Text("Pixel Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorPSFileFunc", (char*)m_Editor_PSFunc.c_str(), m_Editor_PSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! Rasterizer Type
	ImGui::Text("Rasterizer Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Rasterizer Type ComboBox
	const char* RSType[] = { "CULL_BACK", "CULL_FRONT", "CULL_NONE", "WIRE_FRAME" };
	if (ImGui::BeginCombo("##RSTypeComboBox", RSType[(UINT)m_Editor_RSType], 0))
	{
		for (int i = 0; i < (UINT)RS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_RSType == i;
			if (ImGui::Selectable(RSType[i], is_selected))
			{
				m_Editor_RSType = (RS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}

	//! DepthStencil Type
	ImGui::Text("Depth Stencil Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// DepthStencil Type ComboBox
	const char* DSType[] = { "LESS", "LESS_EQUAL", "GRATER", "GRATER_EQUAL", "NO_TEST", "NO_WRITE", "NO_TEST_NO_WRITE" };
	if (ImGui::BeginCombo("##DSTypeComboBox", DSType[(UINT)m_Editor_DSType], 0))
	{
		for (int i = 0; i < (UINT)DS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_DSType == i;
			if (ImGui::Selectable(DSType[i], is_selected))
			{
				m_Editor_DSType = (DS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}

	//! Blend State Type
	ImGui::Text("Blend State Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Blend State Type ComboBox
	const char* BSType[] = { "DEFAULT", "ALPHA_BLEND", "ALPHA_TO_COVERAGE", "ONE_ZERO", "ONE_ONE" };
	if (ImGui::BeginCombo("##BSTypeComboBox", BSType[(UINT)m_Editor_BSType], 0))
	{
		for (int i = 0; i < (UINT)BS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_BSType == i;
			if (ImGui::Selectable(BSType[i], is_selected))
			{
				m_Editor_BSType = (BS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}

	//! Shader Domain
	ImGui::Text("Shader Domain Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Blend State Type ComboBox
	const char* ShaderDomainType[] = { "DOMAIN_OPAQUE", "DOMAIN_MASKED", "DOMAIN_TRANSPARENT", "DOMAIN_POSTPROCESS", "DOMAIN_DEBUG" };
	if (ImGui::BeginCombo("##ShaderDomainTypeComboBox", ShaderDomainType[(UINT)m_Editor_Domain], 0))
	{
		for (int i = 0; i < 5; ++i)
		{
			const bool is_selected = (UINT)m_Editor_Domain == i;
			if (ImGui::Selectable(ShaderDomainType[i], is_selected))
			{
				m_Editor_Domain = (SHADER_DOMAIN)i;
			}
		}
		ImGui::EndCombo();
	}

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
}

void GraphicsShaderEditor::EditGraphicsShaderUI()
{
	//! Key
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strKey = ToString(m_targetGS->GetKey());
	ImGui::InputText("##GraphicsShaderEditorName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! Shader Data Path
	ImGui::Text("ShaderData");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strShaderData = ToString(m_targetGS->GetRelativeShaderDataPath());
	ImGui::InputText("##GraphicsShaderEditorShaderData", (char*)strShaderData.c_str(), strShaderData.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//std::filesystem::path filePath = std::filesystem::current_path().parent_path(); 
	//filePath += "\\..\\Project\\Engine";

	// HLSL 파일명 저장하는 벡터 만들어서 파일명들 채워넣기
	std::filesystem::path filePath = CPathMgr::GetContentPath(); // HLSL 파일이 든 경로로 이동
	filePath = filePath / ".." / ".." / "Project" / "Engine";
	filePath = filePath.lexically_normal();

	vector<string> hlslFilePaths; // HLSL 파일만 찾아서 벡터에 저장
	for (const auto& _filePath : std::filesystem::directory_iterator(filePath))
	{
		if (".hlsl" == _filePath.path().extension().string())
			hlslFilePaths.push_back(_filePath.path().filename().string());
	}

	//! VS FileName	
	ImGui::Text("Vertex Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// VS Filename ComboBox
	static int curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	static char filter[256] = ""; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorVSFilesComboBox", m_Editor_VSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorVSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_VSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! VS Entry Func
	ImGui::Text("Vertex Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorVSFileFunc", (char*)m_Editor_VSFunc.c_str(), m_Editor_VSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! HS FileName	
	ImGui::Text("Hull Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorHSFilesComboBox", m_Editor_HSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorHSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_HSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}
	
	//! HS Entry Func
	ImGui::Text("Hull Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorHSFileFunc", (char*)m_Editor_HSFunc.c_str(), m_Editor_HSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! DS FileName	
	ImGui::Text("Domain Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorDSFilesComboBox", m_Editor_DSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorDSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_DSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! DS Entry Func
	ImGui::Text("Domain Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorDSFileFunc", (char*)m_Editor_DSFunc.c_str(), m_Editor_DSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! GS FileName	
	ImGui::Text("Geometry Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorGSFilesComboBox", m_Editor_GSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorGSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_GSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! GS Entry Func
	ImGui::Text("Geometry Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorGSFileFunc", (char*)m_Editor_GSFunc.c_str(), m_Editor_GSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! PS FileName	
	ImGui::Text("Pixel Shader");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// HS Filename ComboBox
	curChoose = 0; // 콤보박스에서 선택된 것의 인덱스를 담음
	filter[0] = '\0'; // 검색 필터의 내용을 담음

	if (ImGui::BeginCombo("##GraphicsShaderEditorPSFilesComboBox", m_Editor_PSFileName.c_str(), 0))
	{
		ImGui::InputText("##GraphicsShaderEditorPSFilesComboBoxFilter", filter, IM_ARRAYSIZE(filter));
		ImGui::Separator();

		for (int i = 0; i < hlslFilePaths.size(); ++i)
		{
			if (filter[0] != '\0')
			{
				if (hlslFilePaths[i].find(filter) == std::string::npos) // 찾았는데 없었으면 다음 아이템 검사
					continue;
			}

			// 필터는 그린 것만 화면에 나올 수 있도록 한다..
			if (ImGui::Selectable(hlslFilePaths[i].c_str())) // 콤보 한 줄 단위임
			{
				// 콤보 클릭하면 들어옴
				curChoose = i; // 현재 클릭중인 게 hlslFilePaths[i]임
				m_Editor_PSFileName = hlslFilePaths[curChoose];
			}
		}
		ImGui::EndCombo();
	}

	//! PS Entry Func
	ImGui::Text("Pixel Shader Entry Func");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	ImGui::InputText("##GraphicsShaderEditorPSFileFunc", (char*)m_Editor_PSFunc.c_str(), m_Editor_PSFunc.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	//! Rasterizer Type
	ImGui::Text("Rasterizer Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Rasterizer Type ComboBox
	const char* RSType[] = { "CULL_BACK", "CULL_FRONT", "CULL_NONE", "WIRE_FRAME"};
	if (ImGui::BeginCombo("##RSTypeComboBox", RSType[(UINT)m_Editor_RSType], 0))
	{
		for (int i = 0; i < (UINT)RS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_RSType == i;
			if (ImGui::Selectable(RSType[i], is_selected))
			{
				m_Editor_RSType = (RS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}

	//! DepthStencil Type
	ImGui::Text("Depth Stencil Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// DepthStencil Type ComboBox
	const char* DSType[] = { "LESS", "LESS_EQUAL", "GRATER", "GRATER_EQUAL", "NO_TEST", "NO_WRITE", "NO_TEST_NO_WRITE"};
	if (ImGui::BeginCombo("##DSTypeComboBox", DSType[(UINT)m_Editor_DSType], 0))
	{
		for (int i = 0; i < (UINT)DS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_DSType == i;
			if (ImGui::Selectable(DSType[i], is_selected))
			{
				m_Editor_DSType = (DS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}
	
	//! Blend State Type
	ImGui::Text("Blend State Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Blend State Type ComboBox
	const char* BSType[] = { "DEFAULT", "ALPHA_BLEND", "ALPHA_TO_COVERAGE", "ONE_ZERO", "ONE_ONE"};
	if (ImGui::BeginCombo("##BSTypeComboBox", BSType[(UINT)m_Editor_BSType], 0))
	{
		for (int i = 0; i < (UINT)BS_TYPE::END; ++i)
		{
			const bool is_selected = (UINT)m_Editor_BSType == i;
			if (ImGui::Selectable(BSType[i], is_selected))
			{
				m_Editor_BSType = (BS_TYPE)i;
			}
		}
		ImGui::EndCombo();
	}

	//! Shader Domain
	ImGui::Text("Shader Domain Type");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);

	// Blend State Type ComboBox
	const char* ShaderDomainType[] = { "DOMAIN_OPAQUE", "DOMAIN_MASKED", "DOMAIN_TRANSPARENT", "DOMAIN_POSTPROCESS", "DOMAIN_DEBUG"};
	if (ImGui::BeginCombo("##ShaderDomainTypeComboBox", ShaderDomainType[(UINT)m_Editor_Domain], 0))
	{
		for (int i = 0; i < 5; ++i)
		{
			const bool is_selected = (UINT)m_Editor_Domain == i;
			if (ImGui::Selectable(ShaderDomainType[i], is_selected))
			{
				m_Editor_Domain = (SHADER_DOMAIN)i;
			}
		}
		ImGui::EndCombo();
	}

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
}

void GraphicsShaderEditor::RenderUI()
{
}

void GraphicsShaderEditor::SetTarget(CGraphicsShader* _gs)
{
	m_targetGS = _gs;

	m_Editor_Key.clear();
	m_Editor_ShaderDataPath.clear();
	ZeroMemory(m_Editor_KeyBuffer, sizeof(m_Editor_KeyBuffer));

	m_Editor_Key = ToString(m_targetGS->GetKey());
	m_Editor_ShaderDataPath = ToString(m_targetGS->GetRelativeShaderDataPath());

	// 기존 Graphics Shader 값들 가져옴
	m_Editor_VSFileName = m_targetGS->GetVertexShaderFileName();
	m_Editor_HSFileName = m_targetGS->GetHullShaderFileName();
	m_Editor_DSFileName = m_targetGS->GetDomainShaderFileName();
	m_Editor_GSFileName = m_targetGS->GetGeometryShaderFileName();
	m_Editor_PSFileName = m_targetGS->GetPixelShaderFileName();

	m_Editor_VSFunc = m_targetGS->GetVertexShaderFuncName();
	m_Editor_HSFunc = m_targetGS->GetHullShaderFuncName();
	m_Editor_DSFunc = m_targetGS->GetDomainShaderFuncName();
	m_Editor_GSFunc = m_targetGS->GetGeometryShaderFuncName();
	m_Editor_PSFunc = m_targetGS->GetPixelShaderFuncName();

	m_Editor_RSType = m_targetGS->GetRSType();
	m_Editor_DSType = m_targetGS->GetDSType();
	m_Editor_BSType = m_targetGS->GetBSType();

	m_Editor_Domain = m_targetGS->GetDomain();

	if (GraphicsShaderEditorMode::CREATE == m_EditorMode)
	{
		m_Editor_VSFunc = "main";
		m_Editor_HSFunc = "main";
		m_Editor_DSFunc = "main";
		m_Editor_GSFunc = "main";
		m_Editor_PSFunc = "main";
	}
}

void GraphicsShaderEditor::ReCompile()
{
	if (nullptr == m_targetGS) return;
	//TODO 타겟의 기존 멤버 쉐이더 관련 변수와, Editor의 멤버 변수의 차이를 비교하여
	//TODO 변한 값이 있다면 해당 관련만 컴파일을 진행할 수 있도록 함. 
	////TODO 다같이 한번에 컴파일하면 미생성 Shader까지 함께 생성되는 문제를 방지하기 위해 Shader 단계별 개별 컴파일 구조 검토 중

	// 에디터가 들고있는 값과 기존에 쉐이더에 세팅된 값이 다를 때 -> 컴파일 새로 해야 함!
	if ((m_Editor_VSFileName != m_targetGS->GetVertexShaderFileName())
		|| (m_Editor_VSFunc != m_targetGS->GetVertexShaderFuncName()))
	{
		//m_targetGS->CreateVertexShader(ToWString(m_Editor_VSFileName), m_Editor_VSFunc);
		if (FAILED(m_targetGS->CreateVertexShader(ToWString(m_Editor_VSFileName),m_Editor_VSFunc)))
			return;
	}

	if ((m_Editor_HSFileName != m_targetGS->GetHullShaderFileName()) 
		|| (m_Editor_HSFunc != m_targetGS->GetHullShaderFuncName()))
	{
		if(FAILED(m_targetGS->CreateHullShader(ToWString(m_Editor_HSFileName), m_Editor_HSFunc)))
			return;
	}

	if ((m_Editor_DSFileName != m_targetGS->GetDomainShaderFileName()) 
		|| (m_Editor_DSFunc != m_targetGS->GetDomainShaderFuncName()))
	{
		if (FAILED(m_targetGS->CreateDomainShader(ToWString(m_Editor_DSFileName), m_Editor_DSFunc)))
			return;
	}

	if ((m_Editor_GSFileName != m_targetGS->GetGeometryShaderFileName()) 
		|| (m_Editor_GSFunc != m_targetGS->GetGeometryShaderFuncName()))
	{
		if(FAILED(m_targetGS->CreateGeometryShader(ToWString(m_Editor_GSFileName), m_Editor_GSFunc)))
			return;
	}

	if ((m_Editor_PSFileName != m_targetGS->GetPixelShaderFileName()) 
		|| (m_Editor_PSFunc != m_targetGS->GetPixelShaderFuncName()))
	{
		if (FAILED(m_targetGS->CreatePixelShader(ToWString(m_Editor_PSFileName), m_Editor_PSFunc)))
			return;
	}

	// Render State
	if (m_Editor_RSType != m_targetGS->GetRSType())
		m_targetGS->SetRSType(m_Editor_RSType);

	if (m_Editor_DSType != m_targetGS->GetDSType())
		m_targetGS->SetDSType(m_Editor_DSType);

	if (m_Editor_BSType != m_targetGS->GetBSType())
		m_targetGS->SetBSType(m_Editor_BSType);

	if (m_Editor_Domain != m_targetGS->GetDomain())
		m_targetGS->SetDomain(m_Editor_Domain);

	// Save
	wstring paths = CPathMgr::GetContentPath() + m_targetGS->GetRelativeShaderDataPath();

	if (FAILED(m_targetGS->Save(paths)))
	{
		MessageBox(nullptr, L"Graphics Shader 저장에 실패했습니다.", L"Recompile & Save Failed", MB_OK);
		return;
	}


	SetTarget(m_targetGS);
}

void GraphicsShaderEditor::CreateAndSave()
{
	if (nullptr == m_targetGS) return;

	if (m_Editor_Key.empty()) // Key가 없으면 생성 불가
	{
		MessageBox(nullptr, L"Graphics Shader 이름을 입력해주세요.", L"Create Graphics Shader Failed", MB_OK);
		return;
	}
	m_targetGS->SetName(ToWString(m_Editor_Key)); // 이름 설정

	
    // Shader 생성
    // 에디터에서 선택된 Shader만 생성함
	if (!m_Editor_VSFileName.empty())
	{
		if (FAILED(m_targetGS->CreateVertexShader(ToWString(m_Editor_VSFileName),m_Editor_VSFunc)))
			return;
	}

	if (!m_Editor_HSFileName.empty())
	{
		if (FAILED(m_targetGS->CreateHullShader(ToWString(m_Editor_HSFileName), m_Editor_HSFunc)))
			return;
	}

	if (!m_Editor_DSFileName.empty())
	{
		if (FAILED(m_targetGS->CreateDomainShader(ToWString(m_Editor_DSFileName),m_Editor_DSFunc)))
			return;
	}

	if (!m_Editor_GSFileName.empty())
	{
		if (FAILED(m_targetGS->CreateGeometryShader(ToWString(m_Editor_GSFileName),m_Editor_GSFunc)))
			return;
	}

	if (!m_Editor_PSFileName.empty())
	{
		if (FAILED(m_targetGS->CreatePixelShader(ToWString(m_Editor_PSFileName),m_Editor_PSFunc)))
			return;
	}

	// Render State들 세팅
	m_targetGS->SetRSType(m_Editor_RSType);
	m_targetGS->SetDSType(m_Editor_DSType);
	m_targetGS->SetBSType(m_Editor_BSType);
	m_targetGS->SetDomain(m_Editor_Domain);

	
	// 애셋 매니저에서 애셋 추가
	CAssetMgr::GetInst()->AddAsset<CGraphicsShader>(m_targetGS->GetName(), m_targetGS);
	wstring path = CPathMgr::GetContentPath() + m_targetGS->GetRelativeShaderDataPath();

	m_targetGS->Save(path);

	m_EditorMode = GraphicsShaderEditorMode::EDIT;
	SetTarget(m_targetGS);
}

void GraphicsShaderEditor::DragDropGraphicsShader()
{
	// 무언가 Drag해서 들어온 항목이 this에 Drop되었을 때
	if (ImGui::BeginDragDropTarget())
	{
		// Outliner의 것만(즉 GO) Drop된 걸로 인정한다.
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		// Drop이 되어야 payload가 채워짐.
		if (nullptr != payload)
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::GRAPHICS_SHADER == pAsset->GetType())
			{
				m_EditorMode = GraphicsShaderEditorMode::EDIT;
				SetTarget((CGraphicsShader*)pAsset.Get());
			}
		}
		ImGui::EndDragDropTarget();
	}
}
