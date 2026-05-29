#include "pch.h"
#include "GraphicsShaderEditor.h"

GraphicsShaderEditor::GraphicsShaderEditor()
	: EditorUI("GraphicsShaderEditor", "##GraphicsShaderEditor")
	, m_targetGS(nullptr)
	, startOffset(100)
	, nextItemWidth(200)
	, WindowFullSizeX(0)
{
}

GraphicsShaderEditor::~GraphicsShaderEditor()
{
}

void GraphicsShaderEditor::render_tick()
{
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
		}
	}
	else
	{
		WindowFullSizeX = ImGui::GetWindowSize().x - 6; // (6은 오프셋)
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
	// Name
	// Vertex Shader 파일, 함수명
	// pixel Shader 파일, 함수명
	// Topology
	// Rasterize Type
	// Depth Stencil Type
	// Blend State Type
	// Shader Domain Type
	// 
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
				//Ptr<CGraphicsShader> pGraphicsShader = (CGraphicsShader*)pAsset.Get();
				m_targetGS = (CGraphicsShader*)pAsset.Get();
				//TODO 그래픽스 쉐이더 데이터 로드 함수 만들기 --? 만들 필요가 있을까 그냥 값을 넣어주면 되는건데..

			}
		}
		ImGui::EndDragDropTarget();
	}
}
