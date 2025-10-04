#include "pch.h"
#include "DynamicMtrlSetting.h"

#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CGameObject.h>
#include <Engine/CRenderComponent.h>

#include "ListUI.h"

DynamicMtrlSetting::DynamicMtrlSetting()
	: EditorUI("DynamicMtrlSetting", "##DynamicMtrlSetting")
	, m_TargetGO(nullptr)
	, startOffset(120)
	, nextItemWidth(140)
	, WindowFullSizeX(0)
	, m_clickedTex(-1)
{
	SetModal(true);
	SetModalSize(ImVec2(600.f, 800.f));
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

	//! 일반Popup - Texture Select
	if (ImGui::BeginPopup("TextureSelect"))
	{
		if (ImGui::BeginListBox("##TextureAssetList", ImVec2(350, 300)))
		{
			vector<string> vecTitles;
			CAssetMgr::GetInst()->GetAssetNames(ASSET_TYPE::TEXTURE, vecTitles);
			for (int i = 0; i < vecTitles.size(); ++i)
			{
				bool bSelected = (i == m_clickedTex);

				if (ImGui::Selectable(vecTitles[i].c_str(), bSelected))
				{
					m_clickedTex = i;
				}

				// Item을 더블클릭 했을 때
				if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) // == 더블클릭
				{
					(this->DynamicMtrlSetting::OnTextureSelected)((DWORD_PTR)&vecTitles[m_clickedTex]);
				}
			}

			ImGui::EndListBox();
		}
		ImGui::EndPopup();
	}

	//! CollapsingHeader - Texture Parameter
	map<TEX_PARAM, Ptr<CTexture>> texParam = RenderCom->GetMapDynamicMtrlSettingTexParam();
	const vector<tShaderTexParam>& texDesc = pShader->GetTexParam();

	if (ImGui::CollapsingHeader("TEXTURE PARAMETER"))
	{
		for (UINT i = 0; i < TEX_PARAM::END; ++i)
		{
			// Description 로드
			// Description이 쉐이더에 세팅되어 있으면 보여줌. 없으면 기본값 보여줌.
			wstring inputTitle = pShader->FindTexParamDesc((TEX_PARAM)i);
			switch ((SCALAR_PARAM)i)
			{
				case TEX_0 : if (L"" == inputTitle) inputTitle = L"TEX_0(Default)"; break;
				case TEX_1 : if (L"" == inputTitle) inputTitle = L"TEX_1(Default)"; break;
				case TEX_2 : if (L"" == inputTitle) inputTitle = L"TEX_2(Default)"; break;
				case TEX_3 : if (L"" == inputTitle) inputTitle = L"TEX_3(Default)"; break;
				case TEX_4 : if (L"" == inputTitle) inputTitle = L"TEX_4(Default)"; break;
				case TEX_5 : if (L"" == inputTitle) inputTitle = L"TEX_5(Default)"; break;

				case TEXCUBE_0 : if (L"" == inputTitle) inputTitle = L"TEXCUBE_0(Default)"; break;
				case TEXCUBE_1 : if (L"" == inputTitle) inputTitle = L"TEXCUBE_1(Default)"; break;

				case TEXARR_0 : if (L"" == inputTitle) inputTitle = L"TEXARR_0(Default)"; break;
				case TEXARR_1 :	if (L"" == inputTitle) inputTitle = L"TEXARR_1(Default)"; break;
			}

			ImGui::Text(ToString(inputTitle).c_str());
			ImGui::SameLine(startOffset);
			ImGui::SetNextItemWidth(WindowFullSizeX - startOffset);
			ImGui::Separator();

			// Value 로드
			// Value가 없으면 비워둠 // 모달창 띄워져 있어서 ParamUI 함수 사용 불가
			Ptr<CTexture> pTexValue = RenderCom->GetDynamicMtrlSettingTexParam((TEX_PARAM)i);

			//! InputText - Text + 텍스쳐 Key
			ImGui::Text(u8"Texture Key");
			ImGui::SameLine(startOffset);
			ImGui::SetNextItemWidth(WindowFullSizeX - startOffset -40);

			string strTexName;
			if (nullptr != pTexValue)
				strTexName = ToString(pTexValue->GetKey());
			ImGui::InputText(ToString(L"##" +inputTitle).c_str(), (char*)strTexName.c_str(), strTexName.capacity(), ImGuiInputTextFlags_ReadOnly);

			//! Button - 텍스쳐 선택
			ImGui::SameLine();
			if (ImGui::Button(ToString(L"##Btn" + inputTitle).c_str(), ImVec2(20, ImGui::GetFrameHeight())))
			{
				m_curClickedTexParam = (TEX_PARAM)i;
				ImGui::OpenPopup("TextureSelect");
			}

			//! 텍스쳐 이미지 출력
			if (nullptr == pTexValue)
			{
				// Texture가 없을 땐 테두리만 그릴 거라 Dummy를 냅둠.
				ImGui::Dummy(ImVec2(250.f, 250.f));

				ImVec2 min = ImGui::GetItemRectMin();
				ImVec2 max = ImGui::GetItemRectMax();
				ImGui::GetWindowDrawList()->AddRect(min, max, IM_COL32(100, 100, 100, 255), 0.f, 0, 1.8f);
			}
			else
			{
				// 원본 텍스쳐 사이즈
				float tex_width = pTexValue->GetWidth();
				float tex_height = pTexValue->GetHeight();
				float ratio = tex_height / tex_width;

				// UI에 보여질 텍스쳐 사이즈
				float render_width = 200.f;
				float render_height = render_width * ratio;

				ImGui::Image(pTexValue->GetSRV().Get(), ImVec2(render_width, render_height), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
			}
		}
	}
}

UINT DynamicMtrlSetting::OnTextureSelected(DWORD_PTR _Selected)
{
	// 텍스쳐 받아와서 동적머터리얼 세팅값에 세팅
	string* pStr = (string*)_Selected;
	wstring strTexKey = ToWString(*pStr);
	Ptr<CTexture> pSelectedTex = CAssetMgr::GetInst()->FindAsset<CTexture>(strTexKey);

	m_TargetGO->GetRenderComponent()->SetDynamicMtrlTexParam(m_curClickedTexParam, pSelectedTex);

	return 0;
}