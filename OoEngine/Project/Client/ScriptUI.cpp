#include "pch.h"
#include "ScriptUI.h"

#include <Engine/CScript.h>
#include <Scripts/CScriptMgr.h>

ScriptUI::ScriptUI()
	: ComponentUI("Script", "##ScriptUI", COMPONENT_TYPE::SCRIPT)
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
	ImGui::Text(GetTitle().c_str());
}