#include "pch.h"
#include "GraphicsShaderEditor.h"

GraphicsShaderEditor::GraphicsShaderEditor()
	: EditorUI("GraphicsShaderEditor", "##GraphicsShaderEditor")
	, m_targetGS(nullptr)
	, startOffset(150)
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

		if (ImGui::Button("Recompile"))
		{
			ReCompile();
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
		}
	}
	else
	{
		WindowFullSizeX = ImGui::GetWindowSize().x - 6; // (6은 오프셋)
		EditGraphicsShaderUI();
	}
}

void GraphicsShaderEditor::DeActivate()
{
	m_targetGS = nullptr;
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
}

void GraphicsShaderEditor::EditGraphicsShaderUI()
{
	// Vertex Shader 파일, 함수명
	// pixel Shader 파일, 함수명
	// Topology
	// Rasterize Type
	// Depth Stencil Type
	// Blend State Type
	// Shader Domain Type
	
	//! Key
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strKey = ToString(m_targetGS->GetKey());
	ImGui::InputText("##GraphicsShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! Shader Data Path
	ImGui::Text("ShaderData");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strShaderData = ToString(m_targetGS->GetRelativeShaderDataPath());
	ImGui::InputText("##GraphicsShaderUIShaderData", (char*)strShaderData.c_str(), strShaderData.capacity(), ImGuiInputTextFlags_ReadOnly);

	ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

	// HLSL 파일명 저장하는 벡터 만들어서 파일명들 채워넣기
	path filePath = std::filesystem::current_path().parent_path(); // HLSL 파일이 든 경로로 이동
	filePath += "\\..\\Project\\Engine";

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

void GraphicsShaderEditor::SetTarget(CGraphicsShader* _gs)
{
	m_targetGS = _gs;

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
}

void GraphicsShaderEditor::ReCompile()
{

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
				SetTarget((CGraphicsShader*)pAsset.Get());
				m_EditorMode = GraphicsShaderEditorMode::EDIT;
			}
		}
		ImGui::EndDragDropTarget();
	}
}
