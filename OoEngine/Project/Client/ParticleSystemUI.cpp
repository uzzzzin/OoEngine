#include "pch.h"
#include "ParticleSystemUI.h"

ParticleSystemUI::ParticleSystemUI()
	: ComponentUI("ParticleSystem", "##ParticleSystemUI", COMPONENT_TYPE::PARTICLESYSTEM)
	, startOffset(100)
	, windowFullSizeX(0)
{
}

ParticleSystemUI::~ParticleSystemUI()
{
}

void ParticleSystemUI::render_tick()
{
	windowFullSizeX = ImGui::GetWindowSize().x - 4;
}
