#include "pch.h"
#include "MenuUI.h"

#include <Engine/CEngine.h>
#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>

#include "Inspector.h"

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
        Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");

        if(ImGui::MenuItem(u8"GameObject 积己"))
        {
            CGameObject* pNewGO = new CGameObject;
            pNewGO->AddComponent(new CTransform);
            pNewGO->SetName(L"Empty GameObject");

            GamePlayStatic::SpawnGameObject(pNewGO, 0);
            pInspector->SetTargetGO(pNewGO);
        }

        if (ImGui::BeginMenu(u8"Component 眠啊"))
        {
            CGameObject* pTargetGO = pInspector->GetTargetGO();

            for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
            {
                if (ImGui::MenuItem(COMPONENT_TYPE_STRING[i]))
                {
                    if (nullptr != pTargetGO)
                    {
                        switch (COMPONENT_TYPE(i))
                        {
                        case COMPONENT_TYPE::TRANSFORM:
                            pTargetGO->AddComponent(new CTransform);
                            break;
                        case COMPONENT_TYPE::CAMERA:
                            pTargetGO->AddComponent(new CCamera);
                            break;
                        case COMPONENT_TYPE::COLLIDER2D:
                            pTargetGO->AddComponent(new CCollider2D);
                            break;
                        case COMPONENT_TYPE::COLLIDER3D:

                            break;
                        case COMPONENT_TYPE::ANIMATOR2D:
                            pTargetGO->AddComponent(new CAnimator2D);
                            break;
                        case COMPONENT_TYPE::ANIMATOR3D:

                            break;
                        case COMPONENT_TYPE::LIGHT2D:
                            pTargetGO->AddComponent(new CLight2D);
                            break;
                        case COMPONENT_TYPE::LIGHT3D:
                            break;
                        case COMPONENT_TYPE::MESHRENDER:
                            pTargetGO->AddComponent(new CMeshRender);
                            break;
                        case COMPONENT_TYPE::DECAL:
                            break;
                        case COMPONENT_TYPE::PARTICLESYSTEM:
                            pTargetGO->AddComponent(new CParticleSystem);
                            break;
                        case COMPONENT_TYPE::TILEMAP:
                            pTargetGO->AddComponent(new CTileMap);
                            break;
                        case COMPONENT_TYPE::LANDSCAPE:
                            break;
                        }
                    }
                }
            }

            pInspector->SetTargetGO(pTargetGO);

            ImGui::EndMenu();
        }

        if (ImGui::MenuItem(u8"Prefab 积己"))
        {

        }

        ImGui::EndMenu();
    }
}