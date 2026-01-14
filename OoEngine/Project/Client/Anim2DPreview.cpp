#include "pch.h"
#include "Anim2DPreview.h"

Anim2DPreview::Anim2DPreview()
	: Anim2DEditorPanel("Preview", "##Anim2DPreview")
{
}

Anim2DPreview::~Anim2DPreview()
{
}

void Anim2DPreview::render_tick()
{
	//assert(nullptr != GetTarget());	
	
	//! Test
	//ImGui::Text(ToString(GetTarget()->GetOwner()->GetName()).c_str());
}