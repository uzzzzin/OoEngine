#include "pch.h"
#include "Anim2DTimeline.h"

Anim2DTimeline::Anim2DTimeline()
	: Anim2DEditorPanel("Timeline", "##Anim2DTimeline")
{
}

Anim2DTimeline::~Anim2DTimeline()
{
}

void Anim2DTimeline::render_tick()
{
	//assert(nullptr != GetTarget());

	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());
}