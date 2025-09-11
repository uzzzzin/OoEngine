#include "pch.h"
#include "ScriptUI.h"

#include <Engine/CScript.h>
#include <Scripts/CScriptMgr.h>

#include "ParamUI.h"

ScriptUI::ScriptUI()
	: ComponentUI("Script", "##ScriptUI", COMPONENT_TYPE::SCRIPT)
	, m_TargetScript(nullptr)
	, m_MaxDescWidth(0)
	, m_MaxDescWidthOffset(15)
	, m_MaxItemWidth(150)
	, ClickedTexPropertyIndex(-1)
{
}

ScriptUI::~ScriptUI()
{
}

void ScriptUI::SetScript(CScript* _Script)
{
	m_TargetScript = _Script; 

	string strScriptName = ToString(CScriptMgr::GetScriptName(m_TargetScript));
	SetTitle(strScriptName.c_str());
}

void ScriptUI::render_tick()
{
	// 담당 Script의 Property를 보여줌.
	const vector<tScriptProperty>& vecProperty = m_TargetScript->GetScriptProperty();

	ParamUI::SetDescWidth(m_MaxDescWidth + m_MaxDescWidthOffset, m_MaxItemWidth);

	for (size_t i = 0; i < vecProperty.size(); ++i)
	{
		// Property Desc의 TextSize를 알아내고 MaxDescWidth와 비교한다.
		ImVec2 vCurTextWidth = ImGui::CalcTextSize(vecProperty[i].Desc.c_str());
		if (vCurTextWidth.x >= m_MaxDescWidth + m_MaxDescWidthOffset)
			m_MaxDescWidth = vCurTextWidth.x;

		switch (vecProperty[i].Type)
		{
			case PROPERTY_TYPE::INT:
				ParamUI::Param_DragInt(vecProperty[i].Desc, (int*)vecProperty[i].pData, 1);
				break;
			case PROPERTY_TYPE::FLOAT:
				ParamUI::Param_DragFloat(vecProperty[i].Desc, (float*)vecProperty[i].pData, 1);
				break;
			case PROPERTY_TYPE::VEC2:
				ParamUI::Param_DragVec2(vecProperty[i].Desc, (Vec2*)vecProperty[i].pData, 1);
				break;
			case PROPERTY_TYPE::VEC3:
				ParamUI::Param_DragVec3(vecProperty[i].Desc, (Vec3*)vecProperty[i].pData, 1);
				break;
			case PROPERTY_TYPE::VEC4:
				ParamUI::Param_DragVec4(vecProperty[i].Desc, (Vec4*)vecProperty[i].pData, 1);
				break;
			case PROPERTY_TYPE::TEXTURE:
				ParamUI::RegisterTextureDelegate(this, (UI_DELEGATE_PARAM1)&ScriptUI::OnTextureSelected);
				ParamUI::Param_Tex(vecProperty[i].Desc, *(Ptr<CTexture>*)(vecProperty[i].pData));
				ClickedTexPropertyIndex = i;
				break;
		}
	}
}

UINT ScriptUI::OnTextureSelected(DWORD_PTR _Selected)
{
	string* pStr = (string*)_Selected;
	wstring strTexKey = ToWString(*pStr);
	Ptr<CTexture> pSelectedTex = CAssetMgr::GetInst()->FindAsset<CTexture>(strTexKey);

	assert(nullptr != pSelectedTex);

	// 해당 Texture Property 자리에 텍스쳐 세팅
	const vector<tScriptProperty>& vecProperty = m_TargetScript->GetScriptProperty();
	Ptr<CTexture>* texAdd = (Ptr<CTexture>*)vecProperty[ClickedTexPropertyIndex].pData;
	*texAdd = pSelectedTex;

	ClickedTexPropertyIndex = -1;
	return 0;
}