#include "pch.h"
#include "ParamUI.h"

#include "ImGui/imgui.h"
#include "CImGuiMgr.h"

UINT ParamUI::g_ParamUI_ID = 0;
int ParamUI::g_DescWidth = 0;
int ParamUI::g_nextItemWidth = 0;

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
	ImGui::Text(_strName.c_str());
	ImGui::SameLine(g_DescWidth);

	char key[255] = {};
	sprintf_s(key, 255, "##Image_%d", g_ParamUI_ID++);
  

	Ptr<CTexture> pTex = _Tex;

	if (nullptr == pTex)
		return false;

	ImGui::Image(pTex->GetSRV().Get(), ImVec2(150.f, 150.f), ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f));
	return true;
}