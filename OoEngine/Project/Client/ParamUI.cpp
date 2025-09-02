#include "pch.h"
#include "ParamUI.h"

#include <Engine/CAssetMgr.h>

#include "ImGui/imgui.h"
#include "ListUI.h"

UINT ParamUI::g_ParamUI_ID = 0;
int ParamUI::g_DescWidth = 0;
int ParamUI::g_nextItemWidth = 0;

EditorUI* ParamUI::g_Inst = nullptr;
UI_DELEGATE_PARAM1 ParamUI::g_Delegate = nullptr;

int ParamUI::Param_DragInt(const string& _strName, int* _pInOut, int _Speed)
{
	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragInt_%d", g_ParamUI_ID++);

	if (ImGui::DragInt(key, _pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragFloat(const string& _strName, float* _pInOut, float _Speed)
{
	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragFloat_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat(key, _pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragVec2(const string& _strName, Vec2* _pInOut, float _Speed)
{
	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragVec2_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat2(key, *_pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragVec4(const string& _strName, Vec4* _pInOut, float _Speed)
{
	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragVec4_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat4(key, *_pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragMat(const string& _strName, Matrix* _pInOut, float _Speed)
{
	return false;
}

int ParamUI::Param_Tex(const string& _strName, Ptr<CTexture> _Tex)
{
	int bBtnClicked = false;

	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##InputTex_%d", g_ParamUI_ID++);

	Ptr<CTexture> pTex = _Tex;

	// 텍스쳐 이름 출력
	string strTexName;
	if (nullptr != pTex)
		strTexName = ToString(pTex->GetKey());
	ImGui::InputText(key, (char*)strTexName.c_str(), strTexName.capacity(), ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();

	// 텍스쳐 선택해서 갈아끼울 수 있게 - ListUI 버튼
	sprintf_s(key, 255, "##TexButton_%d", g_ParamUI_ID++);
	if (ImGui::Button(key, ImVec2(22, 22)))
	{
		ListUI* pListUI = CImGuiMgr::GetInst()->FindEditorUI<ListUI>("List");

		// 버튼이 눌렸을 때 -> ListUI 활성화
		if (nullptr != pListUI)
		{
			if (true == pListUI->SetActive(true))
			{
				pListUI->SetFocus();
				pListUI->SetModal(true);

				vector<string> vecTitles;
				CAssetMgr::GetInst()->GetAssetNames(ASSET_TYPE::TEXTURE, vecTitles);
				pListUI->AddItem(vecTitles);

				if(nullptr != g_Inst && nullptr != g_Delegate)
				{
					pListUI->RegisterDBClickDelegate(g_Inst, (UI_DELEGATE_PARAM1)g_Delegate);

					g_Inst = nullptr;
					g_Delegate = nullptr;
				}
			}
			else
			{
				// true라 열려있는데 버튼 또 누른 상태 --> ListUI 비활성화
				pListUI->SetActive(false);
			}
		}

		bBtnClicked = true;
	}

	// 텍스쳐 이미지 출력
	if (nullptr == pTex)
	{
		// Texture가 없을 땐 테두리만 그릴 거라 Dummy를 냅둠.
		ImGui::Dummy(ImVec2(250.f, 250.f));

		ImVec2 min = ImGui::GetItemRectMin();
		ImVec2 max = ImGui::GetItemRectMax();
		ImGui::GetWindowDrawList()->AddRect(min, max, IM_COL32(100, 100, 100, 255), 0.f, 0, 1.8f);
	}
	else
	{
		ImGui::Image(pTex->GetSRV().Get(), ImVec2(250.f, 250.f), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
	}

	return  bBtnClicked;
}