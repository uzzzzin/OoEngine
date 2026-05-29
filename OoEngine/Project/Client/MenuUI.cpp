#include "pch.h"
#include "MenuUI.h"

#include <Engine/CEngine.h>
#include <Engine/CLevelMgr.h>
#include <Engine/CCollisionMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>
#include <Engine/CGameObject.h>
#include <Engine/components.h>
#include <Engine/CScript.h>

#include <Scripts/CScriptMgr.h>

#include "CEditorMgr.h"
#include "Inspector.h"
#include "ContentUI.h"
#include "CLevelSaveLoad.h"
#include "TileMapEditor.h"
#include "AtlasMaker.h"
#include "GraphicsShaderEditor.h"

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

        Item_Editor();

        Item_Layer();

        Item_LevelState();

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
        if (ImGui::MenuItem("Save Level"))
        {
            wchar_t Buff[255] = {};

            OPENFILENAME ofn = {};
            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = nullptr;
            ofn.lpstrFile = Buff;
            ofn.lpstrFile[0] = '\0';
            ofn.nMaxFile = 255;
            ofn.lpstrFilter = L"level\0*.lv\0All\0*.*";
            ofn.nFilterIndex = 0;
            ofn.lpstrFileTitle = NULL;
            ofn.nMaxFileTitle = 0;

            // 탐색창 초기 위치
            wstring strInitPath = CPathMgr::GetContentPath();
            strInitPath += L"level\\";
            ofn.lpstrInitialDir = strInitPath.c_str();
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetSaveFileName(&ofn))
            {
                if (nullptr != CUR_LEVEL)
                {
                    CLevelSaveLoad::SaveLevel(CUR_LEVEL, Buff);
                }
            }

            // MessageBox
            if (ImGui::BeginPopupModal(u8"Level Save"))
            {
                 ImGui::Text(u8"Level이 저장되었습니다.");
                 ImGui::Separator();

                 if (ImGui::Button(u8"확인", ImVec2(ImGui::GetItemRectSize().x, 25)))
                     ImGui::CloseCurrentPopup();
                 ImGui::EndPopup();
            }
        }

        if (ImGui::MenuItem("Load Level"))
        {
            wchar_t Buff[255] = {};

            OPENFILENAME ofn = {};

            ofn.lStructSize = sizeof(ofn);
            ofn.hwndOwner = nullptr;
            ofn.lpstrFile = Buff;
            ofn.lpstrFile[0] = '\0';
            ofn.nMaxFile = 255;
            ofn.lpstrFilter = L"level\0*.lv\0All\0*.*";
            ofn.nFilterIndex = 0;
            ofn.lpstrFileTitle = NULL;
            ofn.nMaxFileTitle = 0;

            // 탐색창 초기 위치
            wstring strInitPath = CPathMgr::GetContentPath();
            strInitPath += L"level\\";
            ofn.lpstrInitialDir = strInitPath.c_str();
            ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

            if (GetOpenFileName(&ofn))
            {
                CLevel* pLoadedLevel = CLevelSaveLoad::LoadLevel(Buff);
                GamePlayStatic::ChangeLevel(pLoadedLevel, LEVEL_STATE::STOP);
                Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
                pInspector->SetTargetGO(nullptr);
            }
        }

        ImGui::EndMenu();
    }
}

void MenuUI::Item_LevelState()
{
    ImVec2 barPos = ImGui::GetWindowPos(); // 메뉴바 좌상단 스크린 좌표
    ImGui::SetCursorScreenPos(ImVec2(ImGui::GetWindowSize().x/2-100, barPos.y));

    CLevel* pCurLevel = CUR_LEVEL;
    LEVEL_STATE State = pCurLevel->GetState();

    bool IsPlayState = State == LEVEL_STATE::PLAY;
    bool IsPauseState = State == LEVEL_STATE::PAUSE;
    bool IsStopState = State == LEVEL_STATE::STOP;

    // STOP
    ImGui::BeginDisabled(true == IsStopState);
    {
        if (ImGui::Button("STOP"))
        {
            wstring strLevelPath = CPathMgr::GetContentPath();
            strLevelPath += L"level\\temp.lv";
            CLevel* pLoadedLevel = CLevelSaveLoad::LoadLevel(strLevelPath);
            GamePlayStatic::ChangeLevel(pLoadedLevel, LEVEL_STATE::STOP);

            Inspector* pInspector = CImGuiMgr::GetInst()->FindEditorUI<Inspector>("Inspector");
            pInspector->SetTargetGO(nullptr);
        }
    }
    ImGui::EndDisabled();
    ImGui::SameLine();

    // PLAY
    ImGui::BeginDisabled(true == IsPlayState);
    {
        if (ImGui::Button(u8"PLAY"))
        {
            if (LEVEL_STATE::STOP == pCurLevel->GetState())
            {
                // 임시로 STOP 상태일 때의 레벨을 저장하고 PLAY 진행
                wstring strLevelPath = CPathMgr::GetContentPath();
                strLevelPath += L"level\\temp.lv";
                CLevelSaveLoad::SaveLevel(pCurLevel, strLevelPath);
            }

            GamePlayStatic::ChangeLevelState(LEVEL_STATE::PLAY);
        }
    }
    ImGui::EndDisabled();
    ImGui::SameLine();

    // PAUSE
    ImGui::BeginDisabled(false == IsPlayState);
    {
        if (ImGui::Button(u8"PAUSE"))
        {
            GamePlayStatic::ChangeLevelState(LEVEL_STATE::PAUSE);
        }
    }
    ImGui::EndDisabled();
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

        if (ImGui::BeginMenu(u8"Component"))
        {
            CGameObject* pTargetGO = pInspector->GetTargetGO();

            ImGui::BeginDisabled(nullptr == pTargetGO);
            
            for (UINT i = 0; i < (UINT)COMPONENT_TYPE::END; ++i)
            {
                if (ImGui::BeginMenu(COMPONENT_TYPE_STRING[i]))
                {
                    if (ImGui::MenuItem(u8"추가"))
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
                    
                    if (ImGui::MenuItem(u8"삭제"))
                    {
                        switch (COMPONENT_TYPE(i))
                        {
                        case COMPONENT_TYPE::TRANSFORM:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::TRANSFORM);
                            break;
                        case COMPONENT_TYPE::CAMERA:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::CAMERA);
                            break;
                        case COMPONENT_TYPE::COLLIDER2D:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::COLLIDER2D);
                            break;
                        case COMPONENT_TYPE::COLLIDER3D:

                            break;
                        case COMPONENT_TYPE::ANIMATOR2D:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::ANIMATOR2D);
                            break;
                        case COMPONENT_TYPE::ANIMATOR3D:

                            break;
                        case COMPONENT_TYPE::LIGHT2D:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::LIGHT2D);
                            break;
                        case COMPONENT_TYPE::LIGHT3D:
                            break;
                        case COMPONENT_TYPE::MESHRENDER:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::MESHRENDER);
                            break;
                        case COMPONENT_TYPE::DECAL:
                            break;
                        case COMPONENT_TYPE::PARTICLESYSTEM:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::PARTICLESYSTEM);
                            break;
                        case COMPONENT_TYPE::TILEMAP:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::TILEMAP);
                            break;
                        case COMPONENT_TYPE::LANDSCAPE:
                            break;
                        case COMPONENT_TYPE::STATEMACHINE:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::STATEMACHINE);
                            break;
                        case COMPONENT_TYPE::MOVEMENT:
                            pTargetGO->RemoveComponent(COMPONENT_TYPE::MOVEMENT);
                            break;
                        }
                    }
                    ImGui::EndMenu();
                }
            }

            ImGui::EndDisabled();
            pInspector->SetTargetGO(pTargetGO);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu(u8"Script"))
        {
            CGameObject* pTargetGO = pInspector->GetTargetGO();
            
            ImGui::BeginDisabled(nullptr == pTargetGO);
            
            vector<wstring> vecScriptName;
            CScriptMgr::GetScriptInfo(vecScriptName);

            for (UINT i = 0; i < vecScriptName.size(); ++i)
            {
                string scriptName = ToString(vecScriptName[i]);
                if (ImGui::BeginMenu(scriptName.c_str()))
                {
                    if (ImGui::MenuItem(u8"추가"))
                    {
                        CScript* pNewScript = CScriptMgr::GetScript(vecScriptName[i]);
                        pTargetGO->AddComponent(pNewScript);
                    }

                    if (ImGui::MenuItem(u8"삭제"))
                    {
                        pTargetGO->RemoveScript(i);
                    }

                    ImGui::EndMenu();
                }

            }

            ImGui::EndDisabled();
            pInspector->SetTargetGO(pTargetGO);
            ImGui::EndMenu();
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

        if (ImGui::MenuItem(u8"Graphics Shader Editor 열기"))
        {
            GraphicsShaderEditor* pGraphicsShaderEditor = CImGuiMgr::GetInst()->FindEditorUI<GraphicsShaderEditor>("GraphicsShaderEditor");
            pGraphicsShaderEditor->SetActive(true);
        }

        ImGui::EndMenu();
    }
}

void MenuUI::Item_Editor()
{
    if (ImGui::BeginMenu("Editor"))
    {
        if (ImGui::MenuItem("TileMap Editor"))
        {
            TileMapEditor* pTileMapEditor = CImGuiMgr::GetInst()->FindEditorUI<TileMapEditor>("TileMapEditor"); 
            pTileMapEditor->SetActive(true);
        }

        if (ImGui::MenuItem("Atlas Maker"))
        {
            AtlasMaker* pAtlasMaker = CImGuiMgr::GetInst()->FindEditorUI<AtlasMaker>("AtlasMaker");
            pAtlasMaker->SetActive(true);
        }

        ImGui::EndMenu();
    }
}

void MenuUI::Item_Layer()
{
    if (ImGui::BeginMenu("Layer"))
    {
        if(ImGui::BeginMenu(u8"Layer간 충돌 관리"))
        {
            ImGui::Text(u8"제가 보이세요?");

            Layer_Collision();

            ImGui::EndMenu();
        }

        ImGui::Text(u8"좌클릭 : 해당 레이어만 렌더링");
        ImGui::Text(u8"우클릭 : 레이어 이름 변경");
        ImGui::Separator();
        ImGui::Text(u8"레벨을 꼭 저장해야 반영됩니다.");
        ImGui::Separator();

        static char renameBuf[256] = {};
        static bool bSaveOK = false;
        int renameClickedLayer = -1; // -1이면 기본값
        int renderClickedLayer = -3; // -3이 기본값, -2: AllActive, -1 : AllDeActive, 0-31 : Layer

        // 레이어 렌더링 모두 활성화
        if (ImGui::MenuItem("Layer All Active"))
        {
            renderClickedLayer = -2;
            CEditorMgr::GetInst()->RenderLayer(renderClickedLayer);
        }

        // 레이어 렌더링 모두 비활성화
        if (ImGui::MenuItem("Layer All DeActive"))
        {
            renderClickedLayer = -1;
            CEditorMgr::GetInst()->RenderLayer(renderClickedLayer);
        }

        ImGui::Separator();
        for (int i = 0; i < LAYER_MAX; ++i)
        {
            ImGui::PushID(i);
            wstring originName = CUR_LEVEL->GetLayer(i)->GetName();

            wstring uiName = std::to_wstring(i) + L" : ";
            uiName += originName;

            // 해당 레이어만 렌더링
            if (ImGui::MenuItem(ToString(uiName).c_str()))
            {
                renderClickedLayer = i;
                CEditorMgr::GetInst()->RenderLayer(renderClickedLayer);
            }

            // 우클릭 누르면 Layer 이름을 변경할 수 있도록 함.
            if (ImGui::BeginPopupContextItem())
            {
                ImGui::Text("Name ");
                ImGui::SameLine();
                ImGui::InputText("##LayerName", renameBuf, sizeof(renameBuf));
                ImGui::SameLine();
                if(ImGui::Button(u8"OK")) 
                {
                    bSaveOK = true;
                    renameClickedLayer = i;
                }
                ImGui::EndPopup();
            }

            ImGui::PopID();
        }

        if (true == bSaveOK && -1 != renameClickedLayer)
        {
            // 레이어 이름 변경
            CUR_LEVEL->GetLayer(renameClickedLayer)->SetName(ToWString(renameBuf));

            // 기본 세팅으로 되돌림
            bSaveOK = false;
            renameClickedLayer = -1;

             ImGui::CloseCurrentPopup();
        }

        ImGui::EndMenu();
    }
}

void MenuUI::Layer_Collision()
{
    const UINT* pMatrix = CCollisionMgr::GetInst()->GetLayerMatrix();

    for (int row = 0; row < LAYER_MAX; ++row) // row
    {
        UINT rowMask = pMatrix[row];   // 현재 row 비트마스크

        for (int col = 0; col < LAYER_MAX; ++col) // col
        {
            char id[32]; // 고유 ID 생성
            snprintf(id, sizeof(id), "##c_%02d_%02d", row, col);

            bool checked = (rowMask & (1u << col)) != 0; // col번째 비트 마스크

            // 좌하삼각형만 비활성 (r > c)
            const bool bDisable = (row > col); // 비활성 껐켜
            if (bDisable)
                ImGui::BeginDisabled(true);

            if (ImGui::Checkbox(id, &checked))
            {
                CCollisionMgr::GetInst()->LayerCollisionActiveToggle(row, col);
            }

            // 체크박스 호버 시, 툴팁으로 레이어 이름 보여줌
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
            {
                wstring nameR = CUR_LEVEL->GetLayer(row)->GetName();
                wstring nameC = CUR_LEVEL->GetLayer(col)->GetName();

                ImGui::BeginTooltip();
                ImGui::Text(u8"%s  ↔  %s", ToString(nameR).c_str(), ToString(nameC).c_str());
                ImGui::Separator();
                ImGui::Text(u8"Collision: %s", checked ? "ON" : "OFF");
                ImGui::EndTooltip();
            }

            if (bDisable) // 비활성 껐켜
                ImGui::EndDisabled();

            // Layer 32개 한 줄 배치
            if (col != LAYER_MAX - 1)
                ImGui::SameLine();
        }
    }
}
