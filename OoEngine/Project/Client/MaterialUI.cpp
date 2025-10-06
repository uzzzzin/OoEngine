#include "pch.h"
#include "MaterialUI.h"

#include <Engine/CMaterial.h>
#include <Engine/CGraphicsShader.h>
#include <Engine/CAssetMgr.h>

#include "ParamUI.h"

MaterialUI::MaterialUI()
	: AssetUI("MaterialUI", "##MaterialUI", ASSET_TYPE::MATERIAL)
	, startOffset(130)
	, nextItemWidth(200)
	, maxParamItemWidth(0)
	, widthOffset(15)
	, windowFullSizeX(0)
{
}

MaterialUI::~MaterialUI()
{
}

void MaterialUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	Ptr<CMaterial> pMtrl = dynamic_cast<CMaterial*>(GetTarget().Get());
	assert(pMtrl.Get());

	ImGui::Text(u8"여기서는 기본값만 세팅하거나, 비워둡니다.");
	ImGui::Text(u8"GameObject에 적용되는 Dynamic Material은");
	ImGui::Text(u8"Inspector의 GameObject->MeshRender()에서 수정하세요.");

	ImGui::Separator();

	//! 머터리얼 이름
	string strName = ToString(pMtrl->GetKey());
	ImGui::Text("Material Name");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputText("##MaterialNameMaterialUI", (char*)strName.c_str(), strName.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! 연결된 쉐이더 정보
	string strShaderName = (nullptr == pMtrl->GetShader()) ? "" : ToString(pMtrl->GetShader()->GetKey());
	ImGui::Text("Shader Name");
	ImGui::SameLine(startOffset);
	ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
	ImGui::InputText("##MaterialShaderNameMaterialUI", (char*)strShaderName.c_str(), strShaderName.capacity(), ImGuiInputTextFlags_ReadOnly);

	// 쉐이더 DragDrop 받기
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
				pMtrl->SetShader(pGraphicsShader);
			}
		}
		ImGui::EndDragDropTarget();
	}

	//! Material Save Button
	if (ImGui::Button("Material Save", ImVec2(windowFullSizeX - 8, 30)))
	{
		wstring strFilePath = CPathMgr::GetContentPath();
		strFilePath += pMtrl->GetKey();
		pMtrl->Save(strFilePath);
	}

	if (nullptr == pMtrl->GetShader())
		return;

	//! Shader Parameter 정보
	ImGui::SeparatorText("Shader Parameter");

	if (nullptr == pMtrl->GetShader())
		return;

	Ptr<CGraphicsShader> pShader = pMtrl->GetShader();
	vector<tShaderScalarParam> ScalarParam = pShader->GetScalarParam();

	// ParamUI SameLine Width 설정하기
	if(maxParamItemWidth + widthOffset > startOffset)
		ParamUI::SetDescWidth(maxParamItemWidth + widthOffset, nextItemWidth);
	else
		ParamUI::SetDescWidth(startOffset, nextItemWidth);
	
	// SCALAR_PARAM
	for (size_t i = 0; i < ScalarParam.size(); ++i)
	{
		// Parameter의 텍스트 사이즈를 알아내고 Max와 비교한다.
		ImVec2 vCurWidth = ImGui::CalcTextSize(ToString(ScalarParam[i].strDesc).c_str());

		if (maxParamItemWidth + widthOffset < vCurWidth.x)
			maxParamItemWidth = vCurWidth.x;

		// 각 Param에 맞춰 ParamUI 함수 실행
		switch (ScalarParam[i].Param)
		{
		case INT_0:
		case INT_1:
		case INT_2:
		case INT_3:
			ParamUI::Param_DragInt(ToString(ScalarParam[i].strDesc), (int*)pMtrl->GetScalarParam(ScalarParam[i].Param));
			break;
		case FLOAT_0:
		case FLOAT_1:
		case FLOAT_2:
		case FLOAT_3:
			ParamUI::Param_DragFloat(ToString(ScalarParam[i].strDesc), (float*)pMtrl->GetScalarParam(ScalarParam[i].Param), 0.01f);
			break;
		case VEC2_0:
		case VEC2_1:
		case VEC2_2:
		case VEC2_3:
			ParamUI::Param_DragVec2(ToString(ScalarParam[i].strDesc), (Vec2*)pMtrl->GetScalarParam(ScalarParam[i].Param));
			break;
		case VEC4_0:
		case VEC4_1:
		case VEC4_2:
		case VEC4_3:
			ParamUI::Param_DragVec4(ToString(ScalarParam[i].strDesc), (Vec4*)pMtrl->GetScalarParam(ScalarParam[i].Param));
			break;
		case MAT_0:
		case MAT_1:
		case MAT_2:
		case MAT_3:
			ParamUI::Param_DragMat(ToString(ScalarParam[i].strDesc), (Matrix*)pMtrl->GetScalarParam(ScalarParam[i].Param));
			break;
		}
	}

	//! TEX_PARAM
	ImGui::Separator();
	vector<tShaderTexParam> TexParam = pShader->GetTexParam();
	for (size_t i = 0; i < TexParam.size(); ++i)
	{
		ImVec2 vCurWidth = ImGui::CalcTextSize(ToString(TexParam[i].strDesc).c_str());

		if (maxParamItemWidth + widthOffset < vCurWidth.x)
			maxParamItemWidth = vCurWidth.x;

		// ListUI가 더블클릭 되었을 때 호출될 Delegate 등록(Inst, Func 넘겨주기)
		ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&MaterialUI::OnTextureSelected);
		// 버튼이 눌림
		if (true == ParamUI::Param_Tex(ToString(TexParam[i].strDesc), pMtrl->GetTexParam(TexParam[i].Param)))
		{
			curClickedTexParam = TexParam[i].Param;
		}
		
		ImGui::NewLine();
	}
}

void MaterialUI::OnTargetChanged()
{
	maxParamItemWidth = 0;
}

UINT MaterialUI::OnTextureSelected(DWORD_PTR _Selected)
{
	// 텍스쳐 받아와서
	string* pStr = (string*)_Selected;
	wstring strTexKey = ToWString(*pStr);
	Ptr<CTexture> pSelectedTex = CAssetMgr::GetInst()->FindAsset<CTexture>(strTexKey);

	assert(nullptr != GetTarget() && nullptr != pSelectedTex);

	// 머터리얼 해당 TexParam 자리에 텍스쳐 세팅
	Ptr<CMaterial> pMtrl = dynamic_cast<CMaterial*>(GetTarget().Get());
	pMtrl->SetTexParam(curClickedTexParam, pSelectedTex);

	SetFocus();
	return 0;
}