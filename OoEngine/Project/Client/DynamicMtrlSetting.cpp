#include "pch.h"
#include "DynamicMtrlSetting.h"

#include <Engine/CGameObject.h>
#include <Engine/CRenderComponent.h>

#include "ParamUI.h"

DynamicMtrlSetting::DynamicMtrlSetting()
	: EditorUI("DynamicMtrlSetting", "##DynamicMtrlSetting")
	, m_TargetGO(nullptr)
{
	SetModal(true);
	SetModalSize(ImVec2(500.f, 500.f));
}

DynamicMtrlSetting::~DynamicMtrlSetting()
{
}

void DynamicMtrlSetting::render_tick()
{
	CRenderComponent* RenderCom = m_TargetGO->GetRenderComponent();

	//! CollapsingHeader - Scalar Parameter 
	map<SCALAR_PARAM, ScalarValueType> scalarParam = RenderCom->GetMapDynamicMtrlSettingScalarParam();
	Ptr<CGraphicsShader> pShader = RenderCom->GetMaterial()->GetShader();
	const vector<tShaderScalarParam>& scalarDesc = pShader->GetScalarParam();

	ImGui::SetNextItemWidth(400);
	if (ImGui::CollapsingHeader("SCALAR PARAMETER"))
	{
		for (UINT i = 0; i < 20; ++i)
		{
			wstring inputTitle = pShader->FindScalarParamDesc((SCALAR_PARAM)i);
			//ScalarValueType pValue = RenderCom->GetDynamicMtrlScalarParam((SCALAR_PARAM)i);
			switch ((SCALAR_PARAM)i)
			{
			case INT_0: 
			{
				if (L"" == inputTitle)
				{
					inputTitle = L"INT_0(Default)";
				}
				//TODO UI와 인풋 연결하기
				//ParamUI::Param_DragInt(ToString(inputTitle)); break;

			}

			case INT_1: if (L"" == inputTitle) inputTitle = L"INT_1(Default)"; break;
			case INT_2: if (L"" == inputTitle) inputTitle = L"INT_2(Default)"; break;
			case INT_3: if (L"" == inputTitle) inputTitle = L"INT_3(Default)"; break;
			case FLOAT_0: if (L"" == inputTitle) inputTitle = L"FLOAT_0(Default)"; break;
			case FLOAT_1: if (L"" == inputTitle) inputTitle = L"FLOAT_1(Default)"; break;
			case FLOAT_2: if (L"" == inputTitle) inputTitle = L"FLOAT_2(Default)"; break;
			case FLOAT_3: if (L"" == inputTitle) inputTitle = L"FLOAT_3(Default)"; break;
			case VEC2_0: if (L"" == inputTitle) inputTitle = L"VEC2_0(Default)"; break;
			case VEC2_1: if (L"" == inputTitle) inputTitle = L"VEC2_1(Default)"; break;
			case VEC2_2: if (L"" == inputTitle) inputTitle = L"VEC2_2(Default)"; break;
			case VEC2_3: if (L"" == inputTitle) inputTitle = L"VEC2_3(Default)"; break;
			case VEC4_0: if (L"" == inputTitle) inputTitle = L"VEC4_0(Default)"; break;
			case VEC4_1: if (L"" == inputTitle) inputTitle = L"VEC4_1(Default)"; break;
			case VEC4_2: if (L"" == inputTitle) inputTitle = L"VEC4_2(Default)"; break;
			case VEC4_3: if (L"" == inputTitle) inputTitle = L"VEC4_3(Default)"; break;
			case MAT_0: if (L"" == inputTitle) inputTitle = L"MAT_0(Default)"; break;
			case MAT_1: if (L"" == inputTitle) inputTitle = L"MAT_1(Default)"; break;
			case MAT_2: if (L"" == inputTitle) inputTitle = L"MAT_2(Default)"; break;
			case MAT_3:	if (L"" == inputTitle) inputTitle = L"MAT_3(Default)"; break;
			}

			ImGui::Text(ToString(inputTitle).c_str());

		}
	}

	//! CollapsingHeader - Texture Parameter
	if (ImGui::CollapsingHeader("TEXTURE PARAMETER"))
	{
	}
}