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

int ParamUI::Param_Text(const string& _strName, string& _pInOut, bool _OnTitle, string _hint)
{
	if(true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##InputText_%d", g_ParamUI_ID++);

	// string -> 편집용 버퍼 
	static std::vector<char> buf;
	buf.assign(_pInOut.begin(), _pInOut.end());
	buf.push_back('\0');
	if (buf.size() < 256) buf.resize(256); // 최소 버퍼 크기 보장

	//if (ImGui::InputTextWithHint(key, (char*)_hint.c_str(), (char*)_pInOut.c_str(), _pInOut.capacity()))
	if (ImGui::InputTextWithHint(key, (char*)_hint.c_str(), buf.data(), buf.size()))
	{
		_pInOut = buf.data();
		return true;
	}

	return false;
}

int ParamUI::Param_DragInt(const string& _strName, int* _pInOut, bool _OnTitle, int _Speed)
{
	if (true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragInt_%d", g_ParamUI_ID++);

	if (ImGui::DragInt(key, _pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragFloat(const string& _strName, float* _pInOut, bool _OnTitle, float _Speed)
{
	if (true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragFloat_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat(key, _pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragVec2(const string& _strName, Vec2* _pInOut, bool _OnTitle, float _Speed)
{
	if (true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragVec2_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat2(key, *_pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragVec3(const string& _strName, Vec3* _pInOut, bool _OnTitle, float _Speed)
{
	if (true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragVec3_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat3(key, *_pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragVec4(const string& _strName, Vec4* _pInOut, bool _OnTitle, float _Speed)
{
	if (true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##DragVec4_%d", g_ParamUI_ID++);

	if (ImGui::DragFloat4(key, *_pInOut, _Speed))
		return true;

	return false;
}

int ParamUI::Param_DragMat(const string& _strName, Matrix* _pInOut, bool _OnTitle, float _Speed)
{
	return false;
}

int ParamUI::Param_Tex(const string& _strName, Ptr<CTexture>& _Tex, bool _OnTitle)
{
	int bBtnClicked = false;
	
	if(true == _OnTitle)
	{
		ImGui::Text(_strName.c_str());
		ImGui::SameLine(g_DescWidth);
	}
	ImGui::SetNextItemWidth(g_nextItemWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##InputTex_%d", g_ParamUI_ID++);


	// 텍스쳐 이름 출력
	string strTexName;
	if (nullptr != _Tex)
		strTexName = ToString(_Tex->GetKey());
	ImGui::InputText(key, (char*)strTexName.c_str(), strTexName.capacity(), ImGuiInputTextFlags_ReadOnly);
	ImGui::SameLine();

	// Texture DragDrop 받기
	if (ImGui::BeginDragDropTarget())
	{
		// ContentUI의 것만 Drop된 걸로 인정
		const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Content");

		if (nullptr != payload) // Drop이 되어야 payload가 채워짐.
		{
			DWORD_PTR dwData = 0;
			memcpy(&dwData, payload->Data, payload->DataSize); // Payload->Data는 데이터가 들어있는 주소를 알려줌.

			Ptr<CAsset> pAsset = (CAsset*)dwData;
			if (ASSET_TYPE::TEXTURE == pAsset->GetType())
			{
				_Tex = (CTexture*)pAsset.Get();
			}
		}
		ImGui::EndDragDropTarget();
	}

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
				pListUI->SetModalSize(ImVec2(400, 500));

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
	if (nullptr == _Tex)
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
		float tex_width = _Tex->GetWidth();
		float tex_height = _Tex->GetHeight();
		float ratio = tex_height / tex_width;

		// UI에 보여질 텍스쳐 사이즈
		float render_width = 200.f;
		float render_height = render_width * ratio;

		ImGui::Image(_Tex->GetSRV().Get(), ImVec2(render_width, render_height), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
	}

	return  bBtnClicked;
}