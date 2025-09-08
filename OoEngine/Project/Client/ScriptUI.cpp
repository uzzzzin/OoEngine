#include "pch.h"
#include "ScriptUI.h"

#include <Engine/CScript.h>

ScriptUI::ScriptUI()
	: ComponentUI("Script", "##ScriptUI", COMPONENT_TYPE::SCRIPT)
{
}

ScriptUI::~ScriptUI()
{
}

void ScriptUI::render_tick()
{
	ImGui::Text(ToString(m_TargetScript->GetName()).c_str());
}