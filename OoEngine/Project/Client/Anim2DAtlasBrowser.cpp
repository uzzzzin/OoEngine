#include "pch.h"
#include "Anim2DAtlasBrowser.h"

Anim2DAtlasBrowser::Anim2DAtlasBrowser()
	: Anim2DEditorPanel("AtlasBrowser", "##Anim2DAtalsBrowser")
{
}

Anim2DAtlasBrowser::~Anim2DAtlasBrowser()
{
}

void Anim2DAtlasBrowser::render_tick()
{
	//assert(nullptr != GetTarget());

	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());
}