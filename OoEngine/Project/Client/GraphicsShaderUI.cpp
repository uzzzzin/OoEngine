#include "pch.h"
#include "GraphicsShaderUI.h"

#include <Engine/CGraphicsShader.h>
#include "ParamUI.h"

GraphicsShaderUI::GraphicsShaderUI()
	: AssetUI("GraphicsShader", "##GraphicsShader", ASSET_TYPE::GRAPHICS_SHADER)
    , startOffset(100)
    , nextItemWidth(200)
	, WindowFullSizeX(0)
{
}

GraphicsShaderUI::~GraphicsShaderUI()
{
}

void GraphicsShaderUI::render_tick()
{
	WindowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
	Ptr<CGraphicsShader> pShader = dynamic_cast<CGraphicsShader*>(GetTarget().Get());
	assert(pShader.Get());

	//! Key
	ImGui::Text("Key");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strKey = ToString(pShader->GetKey());
	ImGui::InputText("##GraphicsShaderUIName", (char*)strKey.c_str(), strKey.capacity(), ImGuiInputTextFlags_ReadOnly);

	//! Shader Data Path
	ImGui::Text("ShaderData");
	ImGui::SameLine(startOffset);
	//ImGui::SetNextItemWidth(nextItemWidth);
	ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
	string strShaderData = ToString(pShader->GetRelativeShaderDataPath());
	ImGui::InputText("##GraphicsShaderUIShaderData", (char*)strShaderData.c_str(), strShaderData.capacity(), ImGuiInputTextFlags_ReadOnly);

	// ======================================================================================================================================
 
	//! SCALAR_PARAM 추가
	ImGui::Spacing(); ImGui::SeparatorText("SCALAR_PARAMETER");
	const vector<tShaderScalarParam>& ScalarParam = pShader->GetScalarParam();
	ImGui::Text(u8"Description 버튼을 클릭하면 '수정/삭제'할 수 있어요.");

	//! Popup - Scalar Param Desc 수정용
	bool popupOpen = true;
	ImGui::SetNextWindowSize(ImVec2(420, 400));
	if (ImGui::BeginPopupModal("AddScalarParameter", &popupOpen))
	{
		ImGui::Separator(); ImGui::Text(u8"현재 사용중인 Scalar Param은 색칠이 되어있습니다.");
		ImGui::Separator(); ImGui::Text(u8"Description을 입력하고, Scalar Param을 클릭하면 추가됩니다."); ImGui::Separator();

		// Desc 세팅
		static char buff[256] = "";
		ImGui::Text("Desc"); ImGui::SameLine();
		ImGui::InputTextWithHint("##Desc", u8"Desc 미입력 시, 생성되지 않음.", buff, IM_ARRAYSIZE(buff)); ImGui::Separator();

		char params[5][4] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0} };

		// Scalar Param 기존값 세팅
		for (size_t i = 0; i < ScalarParam.size(); ++i)
		{
			switch (ScalarParam[i].Param)
			{
					case INT_0:
					case INT_1:
					case INT_2:		
					case INT_3:
						params[0][ScalarParam[i].Param] = 1; break;

					case FLOAT_0:
					case FLOAT_1:
					case FLOAT_2:
					case FLOAT_3:
						params[1][ScalarParam[i].Param - FLOAT_0] = 1; break;

					case VEC2_0:
					case VEC2_1:
					case VEC2_2:
					case VEC2_3:
						params[2][ScalarParam[i].Param - VEC2_0] = 1; break;

					case VEC4_0:
					case VEC4_1:
					case VEC4_2:
					case VEC4_3:
						params[3][ScalarParam[i].Param - VEC4_0] = 1; break;

					case MAT_0:				
					case MAT_1:
					case MAT_2:
					case MAT_3:
						params[4][ScalarParam[i].Param - MAT_0] = 1; break;
			}
		}

		// 그리드 값 세팅 및 Select 동작
		if (ImGui::Selectable("INT_0", params[0][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[0][0] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, INT_0);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("INT_1", params[0][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[0][1] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, INT_1);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("INT_2", params[0][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[0][2] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, INT_2);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("INT_3", params[0][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[0][3] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, INT_3);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();
		if (ImGui::Selectable("FLOAT_0", params[1][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[1][0] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, FLOAT_0);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("FLOAT_1", params[1][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[1][1] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, FLOAT_1);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("FLOAT_2", params[1][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[1][2] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, FLOAT_2);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("FLOAT_3", params[1][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30))) 
		{
			if (params[1][3] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, FLOAT_3);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();
		if (ImGui::Selectable("VEC2_0", params[2][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[2][0] == 0)
			{
				string tmpStr = buff;
				if("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[2][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC2_0);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC2_1", params[2][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30))) 
		{
			if (params[2][1] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[2][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC2_1);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC2_2", params[2][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30))) 
		{
			if (params[2][2] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[2][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC2_2);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC2_3", params[2][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30))) 
		{
			if (params[2][3] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[2][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC2_3);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();
		if (ImGui::Selectable("VEC4_0", params[3][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[3][0] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[3][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC4_0);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC4_1", params[3][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[3][1] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[3][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC4_1);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC4_2", params[3][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[3][2] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[3][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC4_2);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("VEC4_3", params[3][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[3][3] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[3][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, VEC4_3);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();

		if (ImGui::Selectable("MAT_0", params[4][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[4][0] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[4][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, MAT_0);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("MAT_1", params[4][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[4][1] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[4][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, MAT_1);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("MAT_2", params[4][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[4][2] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[4][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, MAT_2);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("MAT_3", params[4][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(60, 30)))
		{
			if (params[4][3] == 0)
			{
				string tmpStr = buff;
				if ("" != tmpStr)
				{
					params[4][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddScalarParam(tmpDest, MAT_3);
					buff[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();

		ImGui::EndPopup();
	}

	//! SCALAR_PARAM TABLE
	if (ImGui::BeginTable("##ScalarParameter", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
	{
		ParamUI::SetDescWidth(100);
		ImGui::TableSetupColumn("PARAMETER");
		ImGui::TableSetupColumn(u8"DESCRIPTION(설명)");
		ImGui::TableHeadersRow();

		//! Popup - Scalar Param Desc 수정용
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
					buf[0] = '\0'; // 비우기 (연속 생성 편의)
				}
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(u8" 변경 취소"))
			{
				buf[0] = '\0'; // 비우기 (연속 생성 편의)
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(u8"삭제"))
			{
				pShader->DeleteScalarParam(curChangeDescParam);
				buf[0] = '\0'; // 비우기 (연속 생성 편의)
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

	//! Button - Scalar Param 추가
	ImGui::Spacing();
	if (ImGui::Button(u8"SCALAR PARAMETER 추가", ImVec2(WindowFullSizeX, 30)))
	{
		ImGui::OpenPopup("AddScalarParameter");
	}

	// ===========================================================================================================
	
	//! 현재 TextureParam 목록
	ImGui::Spacing(); ImGui::SeparatorText("TEXTURE_PARAMETER");
	const vector<tShaderTexParam>& texParam = pShader->GetTexParam();

	//! ---------------------------------------------------------------------------------------------

	//! Popup - Texture Param Desc 수정용
	bool popupOpen3 = true;
	ImGui::SetNextWindowSize(ImVec2(550, 400));
	if (ImGui::BeginPopupModal("AddTexParameter", &popupOpen3))
	{
		ImGui::Separator(); ImGui::Text(u8"현재 사용중인 Texture Param은 색칠이 되어있습니다.");
		ImGui::Separator(); ImGui::Text(u8"Description을 입력하고, Texture Param을 클릭하면 추가됩니다."); ImGui::Separator();

		// Desc 세팅
		static char buff_tex[256] = "";
		ImGui::Text("Desc"); ImGui::SameLine();
		ImGui::InputTextWithHint("##Desc", u8"Desc 미입력 시, 생성되지 않음.", buff_tex, IM_ARRAYSIZE(buff_tex)); ImGui::Separator();

		// Texture Param 기존값 세팅
		char params[2][6] = { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 } };
		for (size_t i = 0; i < texParam.size(); ++i)
		{
			switch (texParam[i].Param)
			{
			case TEX_0: params[0][0] = 1; break;
			case TEX_1: params[0][1] = 1; break;
			case TEX_2: params[0][2] = 1; break;
			case TEX_3: params[0][3] = 1; break;
			case TEX_4: params[0][4] = 1; break;
			case TEX_5: params[0][5] = 1; break;
			case TEXCUBE_0: params[1][0] = 1; break;
			case TEXCUBE_1: params[1][1] = 1; break;
			case TEXARR_0: params[1][2] = 1; break;
			case TEXARR_1: params[1][3] = 1; break;
			}
		}

		// 그리드 값 세팅 및 Select 동작
		if (ImGui::Selectable("TEX_0", params[0][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][0] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_0);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEX_1", params[0][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][1] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_1);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEX_2", params[0][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][2] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_2);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEX_3", params[0][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][3] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_3);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEX_4", params[0][4] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][4] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][4] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_4);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEX_5", params[0][5] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[0][5] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[0][5] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEX_5);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();
		if (ImGui::Selectable("TEXCUBE_0", params[1][0] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[1][0] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][0] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEXCUBE_0);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEXCUBE_1", params[1][1] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[1][1] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][1] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEXCUBE_1);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEXARR_0", params[1][2] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[1][2] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][2] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEXARR_0);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Selectable("TEXARR_1", params[1][3] != 0, ImGuiSelectableFlags_DontClosePopups, ImVec2(80, 30)))
		{
			if (params[1][3] == 0)
			{
				string tmpStr = buff_tex;
				if ("" != tmpStr) // Desc 세팅이 되어있다면 Add Scalar Param
				{
					params[1][3] = 1;
					wstring tmpDest = ToWString(tmpStr);
					pShader->AddTexParam(tmpDest, TEXARR_1);
					buff_tex[0] = '\0'; // 비우기 (연속 생성 편의)
				}
			}
		}
		ImGui::Separator();
		ImGui::EndPopup();
	}
 
	//! TEX_PARAM TABLE
	if (ImGui::BeginTable("##TextureParameter", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
	{
		ParamUI::SetDescWidth(100);
		ImGui::TableSetupColumn("PARAMETER");
		ImGui::TableSetupColumn(u8"DESCRIPTION(설명)");
		ImGui::TableHeadersRow();

		//! Popup - Texture Param Desc 수정용
		if (ImGui::BeginPopup("DescInputPopup_tex"))
		{
			static char buf[256] = "";

			ImGui::Text(u8"변경할 Description 내용을 입력하시덩가");
			ImGui::InputText("##name", buf, IM_ARRAYSIZE(buf));

			if (ImGui::Button(u8"변경"))
			{
				for (size_t i = 0; i < texParam.size(); ++i)
				{
					if (curChangeDescTexParam != texParam[i].Param)
						continue;

					wstring desc = wstring(buf, buf + strlen(buf));
					if (false == pShader->ChangeTexParamDesc(curChangeDescTexParam, desc))
						assert(true); // 있는 TexParam을 가져왔는데, 왜 못 찾아요?
					buf[0] = '\0';
				}
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(u8" 변경 취소"))
			{
				buf[0] = '\0';
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button(u8"삭제"))
			{
				pShader->DeleteTexParam(curChangeDescTexParam);
				buf[0] = '\0';
				ImGui::CloseCurrentPopup();
			}

			ImGui::EndPopup();
		}

		for (size_t i = 0; i < texParam.size(); ++i)
		{
			ImGui::TableNextRow();
			switch (texParam[i].Param)
			{
				case TEX_0 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_0"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_0;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEX_1 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_1"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_1;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEX_2 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_2"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_2;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEX_3 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_3"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_3;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEX_4 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_4"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_4;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEX_5 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEX_5"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEX_5;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
 
				case TEXCUBE_0 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEXCUBE_0"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEXCUBE_0;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEXCUBE_1 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEXCUBE_1"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEXCUBE_1;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;

				case TEXARR_0 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEXARR_0"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEXARR_0;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
				case TEXARR_1 :
					ImGui::TableSetColumnIndex(0); ImGui::Text("TEXARR_1"); ImGui::TableSetColumnIndex(1);
					if (ImGui::Button(ToString(texParam[i].strDesc).c_str()))
					{
						curChangeDescTexParam = TEX_PARAM::TEXARR_1;
						ImGui::OpenPopup("DescInputPopup_tex");
					}
					break;
			}
		}

		ImGui::EndTable();
	}

	//! Button - Texture Param 추가
	ImGui::Spacing();
	if (ImGui::Button(u8"TEXTURE PARAMETER 추가", ImVec2(WindowFullSizeX, 30)))
	{
		ImGui::OpenPopup("AddTexParameter");
	}
}