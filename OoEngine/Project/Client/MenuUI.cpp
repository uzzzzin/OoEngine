#include "pch.h"
#include "MenuUI.h"

#include <Engine/CEngine.h>
#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>
#include <Engine/CScript.h>

#include <Scripts/CScriptMgr.h>

#include "Inspector.h"
#include "ContentUI.h"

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

        Item_Asset();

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

        if(ImGui::MenuItem(u8"GameObject 생성"))
        {
            CGameObject* pNewGO = new CGameObject;
            pNewGO->AddComponent(new CTransform);
            pNewGO->SetName(L"Empty GameObject");

            GamePlayStatic::SpawnGameObject(pNewGO, 0);
            pInspector->SetTargetGO(pNewGO);
        }

        if (ImGui::BeginMenu(u8"Component 추가"))
        {
            CGameObject* pTargetGO = pInspector->GetTargetGO();

            ImGui::BeginDisabled(nullptr == pTargetGO);
            
            for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
            {
                if (ImGui::MenuItem(COMPONENT_TYPE_STRING[i]))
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
                    case COMPONENT_TYPE::STATEMACHINE:
                        pTargetGO->AddComponent(new CStateMachine);
                        break;
                    case COMPONENT_TYPE::MOVEMENT:
                        pTargetGO->AddComponent(new CMovement);
                        break;
                    }
                }
            }

            ImGui::EndDisabled();
            pInspector->SetTargetGO(pTargetGO);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu(u8"Script 추가"))
        {
            CGameObject* pTargetGO = pInspector->GetTargetGO();
            
            ImGui::BeginDisabled(nullptr == pTargetGO);
            
            vector<wstring> vecScriptName;
            CScriptMgr::GetScriptInfo(vecScriptName);

            for (UINT i = 0; i < vecScriptName.size(); ++i)
            {
                string scriptName = ToString(vecScriptName[i]);
                if (ImGui::MenuItem(scriptName.c_str()))
                {
                    CScript* pNewScript = CScriptMgr::GetScript(vecScriptName[i]);
                    pTargetGO->AddComponent(pNewScript);
                }
            }

            ImGui::EndDisabled();
            pInspector->SetTargetGO(pTargetGO);
            ImGui::EndMenu();
        }

        if (ImGui::MenuItem(u8"Prefab 생성"))
        {

        }

        ImGui::EndMenu();
    }
}

void MenuUI::Item_Asset()
{
    if (ImGui::BeginMenu("Asset"))
    {
        static char buff[256] = "";
        if (ImGui::BeginMenu(u8"Material 생성"))
        {
            ImGui::Text("Name");
            ImGui::SameLine();

            ImGui::InputTextWithHint("##MtrlName", u8"Name 미입력 시, Material이 생성되지 않음.", buff, IM_ARRAYSIZE(buff));
            ImGui::SameLine();

            if (ImGui::Button("Create"))
            {
                // Mtrl 이름 지정 후 생성
                string name(buff);
                if ("" != name)
                {
                    wstring strMtrlKey = L"material\\" + ToWString(name) + L".mtrl";

                    Ptr <CMaterial> pMtrl = new CMaterial(false);
                    pMtrl->SetName(strMtrlKey);
                    CAssetMgr::GetInst()->AddAsset<CMaterial>(strMtrlKey, pMtrl);

                    wstring strFilePath = CPathMgr::GetContentPath();
                    strFilePath += strMtrlKey;
                    pMtrl->Save(strFilePath);

                    Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
                    pInspector->SetTargetAsset(pMtrl.Get());
                }

                // 비우기 (연속 생성 편의)
                buff[0] = '\0';

                // Mtrl Assets 변경이 있었으니 ContentUI 갱신
                ContentUI* pContent = CImGuiMgr::GetInst()->FindEditorUI<ContentUI>("Content");
                pContent->UpdateContent();
            }
            ImGui::EndMenu();
        }
        else
        {
            // 비우기 (연속 생성 편의)
            //buff[0] = '\0';
        }

        if (ImGui::BeginMenu(u8"FSM 생성"))
        {
            ImGui::Text("Name");
            ImGui::SameLine();

            ImGui::InputTextWithHint("##FSMName", u8"Name 미입력 시, FSM이 생성되지 않음.", buff, IM_ARRAYSIZE(buff));
            ImGui::SameLine();

            if (ImGui::Button("Create"))
            {
                // FSM 이름 지정 후 생성
                string name(buff);
                if ("" != name)
                {
                    wstring strFSMKey = L"FSM\\" + ToWString(name) + L".fsm";
                    wstring strFilePath = CPathMgr::GetContentPath();
                    Ptr <CFSM> pFSM = new CFSM(nullptr, false);

                    if (nullptr != CAssetMgr::GetInst()->FindAsset<CFSM>(strFSMKey))
                    {
                        int value = MessageBoxA(nullptr, "해당 FSM이 이미 존재합니다. \n덮어쓰시겠습니까?", "FSM Already Exist!", MB_YESNO);
                        if (value == IDYES)
                        {
                            pFSM->SetName(strFSMKey);
                            CAssetMgr::GetInst()->AddAsset<CFSM>(strFSMKey, pFSM);

                            strFilePath += strFSMKey;
                            pFSM->Save(strFilePath);

                            Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
                            pInspector->SetTargetAsset(pFSM.Get());
                        }
                    }
                    else
                    {
                        pFSM->SetName(strFSMKey);
                        CAssetMgr::GetInst()->AddAsset<CFSM>(strFSMKey, pFSM);

                        strFilePath += strFSMKey;
                        pFSM->Save(strFilePath);

                        Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
                        pInspector->SetTargetAsset(pFSM.Get());
                    }
                }

                // 비우기 (연속 생성 편의)
                buff[0] = '\0';

                // FSM Assets 변경이 있었으니 ContentUI 갱신
                ContentUI* pContent = CImGuiMgr::GetInst()->FindEditorUI<ContentUI>("Content");
                pContent->UpdateContent();
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenu();
    }
}
