#include "pch.h"
#include "DynamicMtrlSetting.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/CRenderComponent.h>

DynamicMtrlSetting::DynamicMtrlSetting()
	: EditorUI("DynamicMtrlSetting", "##DynamicMtrlSetting")
	, m_TargetGO(nullptr)
	, startOffset(120)
	, nextItemWidth(140)
	, WindowFullSizeX(0)
{
	SetModal(true);
	SetModalSize(ImVec2(500.f, 500.f));
}

DynamicMtrlSetting::~DynamicMtrlSetting()
{
}

void DynamicMtrlSetting::render_tick()
{
	//! Tip
	ImGui::TextDisabled("(?)");
	if (ImGui::IsItemHovered())
		ImGui::SetTooltip(u8"Save는 Menu의 Level Save로 진행");
	ImGui::Separator();

	WindowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)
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
			// Description 로드
			// Description이 쉐이더에 세팅되어 있으면 보여줌. 없으면 기본값 보여줌.
			wstring inputTitle = pShader->FindScalarParamDesc((SCALAR_PARAM)i);
			switch ((SCALAR_PARAM)i)
			{
				case INT_0: if (L"" == inputTitle) inputTitle = L"INT_0(Default)"; break;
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
			ImGui::SameLine(startOffset);
			ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
			ImGui::Separator();

			// Value 로드
			// Value가 없으면 비워둠.
			ScalarValueType pValue = RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i);
			switch ((SCALAR_PARAM)i)
			{
				case INT_0:
				case INT_1:
				case INT_2:
				case INT_3:
				{
					if (true == std::holds_alternative<std::monostate>(pValue)) // monostate값임 == 세팅된 값 없음.
					{
						string id = u8"값이 세팅된 적 없음. 클릭하면 기본값(0)으로 세팅되고 수정 가능.##" + ToString(inputTitle);
						if (ImGui::Button(id.c_str(), ImVec2(WindowFullSizeX - startOffset, ImGui::GetFrameHeight())))
						{
							RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), 0);
						}
					}
					else
					{
						int pTemp = std::get<int>(RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i));
						ImGui::InputInt(ToString(L"##" + inputTitle).c_str(), &pTemp);
						RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), pTemp);
					}
					break;
				}

				case FLOAT_0:
				case FLOAT_1:
				case FLOAT_2:
				case FLOAT_3:
				{
					if (true == std::holds_alternative<std::monostate>(pValue)) // monostate값임 == 세팅된 값 없음.
					{
						string id = u8"값이 세팅된 적 없음. 클릭하면 기본값(0)으로 세팅되고 수정 가능.##" + ToString(inputTitle);
						if (ImGui::Button(id.c_str(), ImVec2(WindowFullSizeX - startOffset, ImGui::GetFrameHeight())))
						{
							RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), 0.f);
						}
					}
					else
					{
						float pTemp = std::get<float>(RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i));
						ImGui::DragFloat(ToString(L"##" + inputTitle).c_str(), &pTemp, 0.01);
						RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), pTemp);
					}
					break;
				}

				case VEC2_0:
				case VEC2_1:
				case VEC2_2:
				case VEC2_3:
				{
					if (true == std::holds_alternative<std::monostate>(pValue)) // monostate값임 == 세팅된 값 없음.
					{
						string id = u8"값이 세팅된 적 없음. 클릭하면 기본값(0)으로 세팅되고 수정 가능.##" + ToString(inputTitle);
						if (ImGui::Button(id.c_str(), ImVec2(WindowFullSizeX - startOffset, ImGui::GetFrameHeight())))
						{
							RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), Vec2());
						}
					}
					else
					{
						Vec2 pTemp = std::get<Vec2>(RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i));
						ImGui::DragFloat2(ToString(L"##" + inputTitle).c_str(), pTemp);
						RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), pTemp);
					}
					break;
				}

				case VEC4_0:
				case VEC4_1:
				case VEC4_2:
				case VEC4_3:
				{
					if (true == std::holds_alternative<std::monostate>(pValue)) // monostate값임 == 세팅된 값 없음.
					{
						string id = u8"값이 세팅된 적 없음. 클릭하면 기본값(0)으로 세팅되고 수정 가능.##" + ToString(inputTitle);
						if (ImGui::Button(id.c_str(), ImVec2(WindowFullSizeX - startOffset, ImGui::GetFrameHeight())))
						{
							RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), Vec4());
						}
					}
					else
					{
						Vec4 pTemp = std::get<Vec4>(RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i));
						ImGui::DragFloat4(ToString(L"##" + inputTitle).c_str(), pTemp);
						RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), pTemp);
					}
					break;
				}

				case MAT_0:
				case MAT_1:
				case MAT_2:
				case MAT_3:
				{
					if (true == std::holds_alternative<std::monostate>(pValue)) // monostate값임 == 세팅된 값 없음.
					{
						string id = u8"값이 세팅된 적 없음. 클릭하면 기본값(0)으로 세팅되고 수정 가능.##" + ToString(inputTitle);
						if (ImGui::Button(id.c_str(), ImVec2(WindowFullSizeX - startOffset, ImGui::GetFrameHeight())))
						{
							RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), 0);
						}
					}
					else
					{
						ImGui::Text(u8"아직 미구현됐달까요......................?");
						//TODO Matrix..
						/*Matrix pTemp = std::get<Matrix>(RenderCom->GetDynamicMtrlSettingScalarParam((SCALAR_PARAM)i));
						ImGui::InputFloat2(ToString(L"##" + inputTitle).c_str(), &pTemp);
						RenderCom->SetDynamicMtrlScalarParam(SCALAR_PARAM(i), pTemp);*/
					}
					break;
				}
			}
		}
	}

	//! CollapsingHeader - Texture Parameter
	
	if (ImGui::CollapsingHeader("TEXTURE PARAMETER"))
	{
	}
}