#include "pch.h"
#include "GraphicsShaderUI.h"

#include <Engine/CGraphicsShader.h>
#include "ParamUI.h"

GraphicsShaderUI::GraphicsShaderUI()
	: AssetUI("GraphicsShader", "##GraphicsShader", ASSET_TYPE::GRAPHICS_SHADER)
    , startOffset(80)
    , nextItemWidth(200)
{
}

GraphicsShaderUI::~GraphicsShaderUI()
{
}

void GraphicsShaderUI::render_tick()
{
	Ptr<CGraphicsShader> pShader = dynamic_cast<CGraphicsShader*>(GetTarget().Get());
	assert(pShader.Get());

	//! Key
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(ImGui::GetWindowSize().x - startOffset);
	string strKey = ToString(pShader->GetKey());
	ImGui::InputText("##GraphicsShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	// 현재 ScalarParam 목록
	ImGui::Spacing(); ImGui::SeparatorText("SCALAR_PARAMETER");
	const vector<tShaderScalarParam>& ScalarParam = pShader->GetScalarParam();
	ImGui::Text(u8"Description을 클릭하면 수정할 수 있어요."); ImGui::Spacing();
	static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg;

	//! SCALAR_PARAM TABLE
	if (ImGui::BeginTable("##ScalarParameter", 2, flags))
	{
		ParamUI::SetDescWidth(100);
		ImGui::TableSetupColumn("PARAMETER");
		ImGui::TableSetupColumn(u8"DESCRIPTION(설명)");
		ImGui::TableHeadersRow();

		//! Scalar Param Desc 수정용 Popup
		if (ImGui::BeginPopup("DescInputPopup"))
		{
			static char buf[256] = "";

			ImGui::Text(u8"변경할 Description 내용을 입력하시덩가");
			ImGui::InputText("##name", buf, IM_ARRAYSIZE(buf));

			if (ImGui::Button(u8"변경"))
			{
				for (size_t i = 0; i < ScalarParam.size(); ++i)
				{
					if (curChangeDescParam != ScalarParam[i].Param)
						continue;

					wstring desc = wstring(buf, buf + strlen(buf));
					if (false == pShader->ChangeScalarParamDesc(curChangeDescParam, desc))
						assert(true); // 있는 ScalarParam을 가져왔는데, 왜 못 찾아요?
				}
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(u8" 변경 취소"))
			{
				ImGui::CloseCurrentPopup();
			}

			ImGui::EndPopup();
		}

		for (size_t i = 0; i < ScalarParam.size(); ++i)
		{
			ImGui::TableNextRow();
			switch (ScalarParam[i].Param)
			{
			case INT_0: 
				ImGui::TableSetColumnIndex(0); ImGui::Text("INT_0"); ImGui::TableSetColumnIndex(1); 
				if(ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::INT_0;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case INT_1:
				ImGui::TableSetColumnIndex(0); ImGui::Text("INT_1"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::INT_1;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case INT_2: 
				ImGui::TableSetColumnIndex(0); ImGui::Text("INT_2"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::INT_2;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case INT_3: 
				ImGui::TableSetColumnIndex(0); ImGui::Text("INT_3"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::INT_3;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			// -----------
			case FLOAT_0:
				ImGui::TableSetColumnIndex(0); ImGui::Text("FLOAT_0"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::FLOAT_0;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case FLOAT_1:
				ImGui::TableSetColumnIndex(0); ImGui::Text("FLOAT_1"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::FLOAT_1;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case FLOAT_2:
				ImGui::TableSetColumnIndex(0); ImGui::Text("FLOAT_2"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::FLOAT_2;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case FLOAT_3:
				ImGui::TableSetColumnIndex(0); ImGui::Text("FLOAT_3"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::FLOAT_3;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			// -----------
			case VEC2_0:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC2_0"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC2_0;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC2_1:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC2_1"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC2_1;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC2_2:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC2_2"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC2_2;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC2_3:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC2_3"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC2_3;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			// -----------
			case VEC4_0:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC4_0"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC4_0;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC4_1:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC4_1"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC4_1;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC4_2:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC4_2"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC4_2;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;
			case VEC4_3:
				ImGui::TableSetColumnIndex(0); ImGui::Text("VEC4_3"); ImGui::TableSetColumnIndex(1);
				if (ImGui::Button(ToString(ScalarParam[i].strDesc).c_str()))
				{
					curChangeDescParam = SCALAR_PARAM::VEC4_3;
					ImGui::OpenPopup("DescInputPopup");
				}
				break;

			case MAT_0:
			case MAT_1:
			case MAT_2:
			case MAT_3:	
				break;
			}
		}

		ImGui::EndTable();
	}

	//! 현재 TextureParam 목록
	ImGui::SeparatorText("TEXTURE_PARAMETER");
}