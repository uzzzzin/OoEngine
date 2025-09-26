#include "pch.h"
#include "MaterialEditor.h"
#include "ParamUI.h"

MaterialEditor::MaterialEditor()
	: EditorUI("MaterialEditor", "##MaterialEditor")
	, startOffset(70)
	, nextItemWidth(100)
	, descOffset(80)
	//, m_IntDescArr{"INT_0", "INT_1", "INT_2", "INT_3"}
	//, m_FloatDescArr{"FLOAT_0", "FLOAT_1", "FLOAT_2", "FLOAT_3"}
	//, m_Vec2DescArr{"VEC2_0", "VEC2_1", "VEC2_2", "VEC2_3"}
	//, m_Vec4DescArr{"VEC4_0", "VEC4_1", "VEC4_2", "VEC4_3"}
	//, m_MatDescArr{"MAT_0", "MAT_1", "MAT_2", "MAT_3"}
{
}

MaterialEditor::~MaterialEditor()
{
}

void MaterialEditor::render_tick()
{	
	//! Save
	if (ImGui::Button("Save", ImVec2(150.f, 30.f)))
	{
		SaveMtrl();
		ImGui::OpenPopup(u8"Material 저장");
	}

	// MessageBox
	if (ImGui::BeginPopupModal(u8"Material 저장"))
	{
		ImGui::Text(u8"Material이 저장되었습니다.");
		ImGui::Separator();

		if (ImGui::Button(u8"확인", ImVec2(ImGui::GetItemRectSize().x, 25)))
			ImGui::CloseCurrentPopup();
		ImGui::EndPopup();
	}

	//! Load
	ImGui::SameLine();
	if (ImGui::Button("Load", ImVec2(150.f, 30.f)))
	{
		LoadMtrl();
	}

	ImGui::Separator();

	if (nullptr == m_TargetMtrl)
		return;

	// ============================================================================================
	// Mtrl Name
	string strName = ToString(m_TargetMtrl->GetKey());
	ImGui::Text("Material Name");
	ImGui::SameLine(130);
	ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::InputText("##MaterialNameMaterialUI", (char*)strName.c_str(), strName.capacity(), ImGuiInputTextFlags_ReadOnly);

	// Mtrl Shader
	string strShaderName = (nullptr == m_TargetMtrl->GetShader()) ? "" : ToString(m_TargetMtrl->GetShader()->GetKey());
	ImGui::Text("Shader Name");
	ImGui::SameLine(130);
	ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::InputText("##MaterialShaderNameMaterialUI", (char*)strShaderName.c_str(), strShaderName.capacity(), ImGuiInputTextFlags_ReadOnly);	

	// Shader DragDrop
	if (ImGui::BeginDragDropTarget())
	{
		// ContentUI의 것만 Drop된 걸로 인정
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		if (nullptr != payload) // Drop이 되어야 payload가 채워짐.
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::GRAPHICS_SHADER == pAsset->GetType())
			{
				Ptr<CGraphicsShader> pGraphicsShader = (CGraphicsShader*)pAsset.Get();
				m_TargetMtrl->SetShader(pGraphicsShader);
				//TODO 쉐이더 세팅되었을 때 다시 Load Param 실시
				LoadParam();
			}
		}
		ImGui::EndDragDropTarget();
	}

	// =============================================================================================
	// Material Parameter
	ImGui::SeparatorText("Material Parameter");
	ParamUI::SetDescWidth(startOffset, nextItemWidth);
	
	Ptr<CGraphicsShader> pShader = m_TargetMtrl->GetShader();
	vector<tShaderScalarParam> ScalarParam = pShader->GetScalarParam();

	//! 기본 세팅
	// INT PARAM 0-3
	if (ImGui::CollapsingHeader("INT_PARAM"))
	{
		descOffset = 50;
		ParamUI::SetDescWidth(descOffset, 80);

		ParamUI::Param_Text("INT_0", m_IntDescArr[0], true, "Desc"); ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[0], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_0), false);
		
		ParamUI::Param_Text("INT_1", m_IntDescArr[1], true, "Desc"); ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[1], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_1), false);

		ParamUI::Param_Text("INT_2", m_IntDescArr[2], true, "Desc"); ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[2], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_2), false);

		ParamUI::Param_Text("INT_3", m_IntDescArr[3], true, "Desc"); ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[3], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_3), false);

		/*ImGui::SetNextItemWidth(descOffset);
		ImGui::InputTextWithHint("##INT_2", "INT_2", (char*)m_IntDescArr[2].c_str(), m_IntDescArr[2].capacity());
		ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[2], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_2), false);
		
		ImGui::SetNextItemWidth(descOffset);
		ImGui::InputTextWithHint("##INT_3", "INT_3", (char*)m_IntDescArr[3].c_str(), m_IntDescArr[3].capacity());
		ImGui::SameLine();
		ParamUI::Param_DragInt(m_IntDescArr[3], (int*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::INT_3), false);*/
	}
	// FLOAT PARAM 0-3
	if (ImGui::CollapsingHeader("FLOAT_PARAM"))
	{
		ParamUI::Param_DragFloat("FLOAT_0", (float*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::FLOAT_0), 0.01f);
		ParamUI::Param_DragFloat("FLOAT_1", (float*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::FLOAT_1), 0.01f);
		ParamUI::Param_DragFloat("FLOAT_2", (float*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::FLOAT_2), 0.01f);
		ParamUI::Param_DragFloat("FLOAT_3", (float*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::FLOAT_3), 0.01f);
	}
	// VEC2 PARAM 0-3
	if (ImGui::CollapsingHeader("VEC2_PARAM"))
	{
		ParamUI::Param_DragVec2("VEC2_0", (Vec2*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC2_0));
		ParamUI::Param_DragVec2("VEC2_1", (Vec2*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC2_1));
		ParamUI::Param_DragVec2("VEC2_2", (Vec2*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC2_2));
		ParamUI::Param_DragVec2("VEC2_3", (Vec2*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC2_3));
	}
	// VEC4 PARAM 0-3
	if (ImGui::CollapsingHeader("VEC4_PARAM"))
	{
		ParamUI::Param_DragVec4("VEC4_0", (Vec4*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC4_0));
		ParamUI::Param_DragVec4("VEC4_1", (Vec4*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC4_1));
		ParamUI::Param_DragVec4("VEC4_2", (Vec4*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC4_2));
		ParamUI::Param_DragVec4("VEC4_3", (Vec4*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::VEC4_3));
	}
	// MAT PARAM 0-3
	if (ImGui::CollapsingHeader("MAT_PARAM"))
	{
		ImGui::Text(u8"미구현");
		/*ParamUI::Param_DragMat("MAT_0", (Matrix*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::MAT_0));
		ParamUI::Param_DragMat("MAT_1", (Matrix*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::MAT_1));
		ParamUI::Param_DragMat("MAT_2", (Matrix*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::MAT_2));
		ParamUI::Param_DragMat("MAT_3", (Matrix*)m_TargetMtrl->GetScalarParam(SCALAR_PARAM::MAT_3));*/
	}

	ImGui::Separator();
	// TEX PARAM 0-5
	if (ImGui::CollapsingHeader("TEX_PARAM"))
	{
		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_0", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_0)))
		{
			curClickedTexParam = TEX_PARAM::TEX_0;
		}

		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_1", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_1)))
		{
			curClickedTexParam = TEX_PARAM::TEX_1;
		}

		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_2", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_2)))
		{
			curClickedTexParam = TEX_PARAM::TEX_2;
		}

		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_3", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_3)))
		{
			curClickedTexParam = TEX_PARAM::TEX_3;
		}

		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_4", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_4)))
		{
			curClickedTexParam = TEX_PARAM::TEX_4;
		}

		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialEditor::OnTexParamTexSelected);
		if (true == ParamUI::Param_Tex("TEX_5", m_TargetMtrl->GetTexParam(TEX_PARAM::TEX_5)))
		{
			curClickedTexParam = TEX_PARAM::TEX_5;
		}
	}
	// TEXCUBE 0-1
	if (ImGui::CollapsingHeader("TEXCUBE_PARAM"))
	{
	}
	// TEXARR 0-1
	if (ImGui::CollapsingHeader("TEXARR_PARAM"))
	{
	}
}

UINT MaterialEditor::OnTexParamTexSelected(DWORD_PTR _Selected)
{
	// 텍스쳐 받아와서
	string* pStr = (string*)_Selected;
	wstring strTexKey = ToWString(*pStr);
	Ptr<CTexture> pSelectedTex = CAssetMgr::GetInst()->FindAsset<CTexture>(strTexKey);

	assert(nullptr != m_TargetMtrl && nullptr != pSelectedTex);

	// 머터리얼 해당 TexParam 자리에 텍스쳐 세팅
	Ptr<CMaterial> pMtrl = dynamic_cast<CMaterial*>(m_TargetMtrl.Get());
	pMtrl->SetTexParam(curClickedTexParam, pSelectedTex);

	return 0;
}

void MaterialEditor::LoadMtrl()
{
	wchar_t Buff[255] = {};

	OPENFILENAME ofn = {};

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = nullptr;
	ofn.lpstrFile = Buff;
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = 255;
	ofn.lpstrFilter = L"Material\0*.mtrl\0All\0*.*";
	ofn.nFilterIndex = 0;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;

	// 탐색창 초기 위치
	wstring strInitPath = CPathMgr::GetContentPath();
	strInitPath += L"material\\";
	ofn.lpstrInitialDir = strInitPath.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetOpenFileName(&ofn))
	{
		wstring pRelativePath = CPathMgr::GetRelativePath(Buff);
		m_TargetMtrl = CAssetMgr::GetInst()->FindAsset<CMaterial>(pRelativePath);
	}

	// Material Scalar Param, Tex Param -> Arr에 기본 세팅하기

	if (nullptr != m_TargetMtrl)
	{
		LoadParam();
	}

}

void MaterialEditor::LoadParam()
{
	// 타겟 Mtrl, Shader 가 없으면 Param 세팅 안 함.
	if (nullptr == m_TargetMtrl || nullptr == m_TargetMtrl->GetShader())
		return;

	// SCALAR_PARAM
	Ptr<CGraphicsShader> pShader = m_TargetMtrl->GetShader();
	vector<tShaderScalarParam> ScalarParam = pShader->GetScalarParam();
	
	// Shader가 들고 있는 Scalar Parameter 세팅
	for (size_t i = 0; i < ScalarParam.size(); ++i)
	{
		switch (ScalarParam[i].Param)
		{
		case INT_0:
		case INT_1:
		case INT_2:
		case INT_3:
		{
			m_IntArr[ScalarParam[i].Param] = *(int*)m_TargetMtrl->GetScalarParam(ScalarParam[i].Param);
			m_IntDescArr[ScalarParam[i].Param] = ScalarParam[i].strDesc;
		}
			break;

		case FLOAT_0:
		case FLOAT_1:
		case FLOAT_2:
		case FLOAT_3:
		{
			m_FloatArr[ScalarParam[i].Param - FLOAT_0] = *(float*)m_TargetMtrl->GetScalarParam(ScalarParam[i].Param);
			m_FloatDescArr[ScalarParam[i].Param - FLOAT_0] = ScalarParam[i].strDesc;
		}
			break;
		case VEC2_0:
		case VEC2_1:
		case VEC2_2:
		case VEC2_3:
		{
			m_Vec2Arr[ScalarParam[i].Param - VEC2_0] = *(Vec2*)m_TargetMtrl->GetScalarParam(ScalarParam[i].Param);
			m_Vec2DescArr[ScalarParam[i].Param - VEC2_0] = ScalarParam[i].strDesc;
		}
			break;
		case VEC4_0:
		case VEC4_1:
		case VEC4_2:
		case VEC4_3:
		{
			m_Vec4Arr[ScalarParam[i].Param - VEC4_0] = *(Vec4*)m_TargetMtrl->GetScalarParam(ScalarParam[i].Param);
			m_Vec4DescArr[ScalarParam[i].Param - VEC4_0] = ScalarParam[i].strDesc;
		}
			break;
		case MAT_0:
		case MAT_1:
		case MAT_2:
		case MAT_3:
			break;
		}
	}

	// TEX_PARAM
}

void MaterialEditor::ClearEditor()
{
}

void MaterialEditor::SaveMtrl()
{
	if (nullptr == m_TargetMtrl || nullptr == m_TargetMtrl->GetShader())
		return;

	Ptr<CGraphicsShader> pShader = m_TargetMtrl->GetShader();

	// 에디터에서 새로 세팅된 Parameter를 저장하기 위해,
	// 기존 세팅을 지우고 재등록
	pShader->VecScalarParamReset();

	for (int i = 0; i < 4; ++i)
	{
		if ("" == m_IntDescArr[i])
			continue;

		m_TargetMtrl->SetScalarParam(SCALAR_PARAM(i), m_IntArr[i]);
		pShader->AddScalarParam(m_IntDescArr[i], SCALAR_PARAM(i));
	}

	//TODO TexParam도 동일 처리
	wstring strFilePath = CPathMgr::GetContentPath();
	strFilePath += m_TargetMtrl->GetKey();
	m_TargetMtrl->Save(strFilePath);
}