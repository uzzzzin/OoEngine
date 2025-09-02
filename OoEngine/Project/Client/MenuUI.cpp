#include "pch.h"
#include "MenuUI.h"

#include <Engine/CEngine.h>

MenuUI::MenuUI()
	: EditorUI("Menu", "##Menu")
{
}

MenuUI::~MenuUI()
{
}

void MenuUI::tick()
{
	if (ImGui::BeginMainMenuBar())
	{
		//render_tick();

		Item_File();

        Item_Level();

        Item_GameObject();

		ImGui::EndMainMenuBar();
	}
}

void MenuUI::render_tick() {};

void MenuUI::Item_File()
{
	if(ImGui::BeginMenu("File"))
	{
		if (ImGui::MenuItem("Exit"))
		{
			DestroyWindow(CEngine::GetInst()->GetMainWind());
		}

		ImGui::EndMenu();
	}
}

void MenuUI::Item_Level()
{
    if (ImGui::BeginMenu("Level"))
    {
        /*if (ImGui::MenuItem("Save Level"))
        {

        }

        if (ImGui::MenuItem("Load Level"))
        {

        }

        ImGui::Separator();

        if (ImGui::MenuItem("Play"))
        {

        }

        if (ImGui::MenuItem("Pause"))
        {

        }

        if (ImGui::MenuItem("Stop"))
        {

        }*/

        ImGui::EndMenu();
    }
}

void MenuUI::Item_GameObject()
{
    if (ImGui::BeginMenu("GameObject"))
    {
        ImGui::EndMenu();
    }
}