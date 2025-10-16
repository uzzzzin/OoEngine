#include "pch.h"
#include "CameraUI.h"

#include <Engine/CRenderMgr.h>
#include <Engine/CCamera.h>
#include <Engine/CLevelMgr.h>
#include <Engine/CLevel.h>
#include <Engine/CLayer.h>

CameraUI::CameraUI()
	: ComponentUI("Camera", "##CameraUI", COMPONENT_TYPE::CAMERA)
    , startOffset(130.f)
    , windowFullSizeX(0)
{
}

CameraUI::~CameraUI()
{
}

void CameraUI::render_tick()
{
    windowFullSizeX = ImGui::GetWindowSize().x - 4; // (4는 오프셋)

	CCamera* pCamera = GetTarget()->Camera();

	PROJ_TYPE ProjType = pCamera->GetProjType();
	int type = int(ProjType);
    vector<CCamera*>& vecCam = CRenderMgr::GetInst()->GetRegisteredCamera();   

	//! Projection Type
	ImGui::Text("Projection Type");

	ImGui::SameLine(startOffset-10);
	if (ImGui::RadioButton("PERSPECTIVE", &type, 0))
		pCamera->SetProjType((PROJ_TYPE)type);

	ImGui::SameLine();
    if(ImGui::RadioButton("ORTHOGRAPHIC", &type, 1))
		pCamera->SetProjType((PROJ_TYPE)type);

    bool IsPerspective = (pCamera->GetProjType() == PROJ_TYPE::PERSPECTIVE);
    bool IsOrthographic = (pCamera->GetProjType() == PROJ_TYPE::ORTHOGRAPHIC);

    //! FOV - Perspective view
    ImGui::BeginDisabled(!IsPerspective);
    {
        ImGui::Text("FOV"); ImGui::SameLine(startOffset);
        float FOV = TO_DEG(pCamera->GetFOV());
        ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
        ImGui::DragFloat("##CameraFOV", &FOV, 0.1f);
        pCamera->SetFOV(TO_RAD(FOV));
    }
    ImGui::EndDisabled();

    //! Scale - Orthographic view
    ImGui::BeginDisabled(!IsOrthographic);
    {
        ImGui::Text("Scale"); ImGui::SameLine(startOffset);
        float Scale = pCamera->GetScale();
        ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
        ImGui::DragFloat("##CameraScale", &Scale, 0.005f);
        
        if (Scale < 0.1f)
            Scale = 0.1f;
        pCamera->SetScale(Scale);
    }
    ImGui::EndDisabled();

    //! Width - Orthographic View 
    ImGui::BeginDisabled(!IsOrthographic);
    {
        ImGui::Text("Width");
        ImGui::SameLine(startOffset);
        float Width = pCamera->GetWidth();
        ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
        if (ImGui::DragFloat("##CameraWidth", &Width, 1.f))
        {
            if (Width < 1.f)
                Width = 1.f;
            pCamera->SetWidth(Width);
        }
    }
    ImGui::EndDisabled();

    //! Aspect Ratio
    ImGui::Text("Aspect Ratio");
    ImGui::SameLine(startOffset);
    float ratio = pCamera->GetAspectRatio();
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
    ImGui::InputFloat("##CameraAspectRatio", &ratio, 0, ImGuiInputTextFlags_ReadOnly);

    //! Near
    float Near = pCamera->GetNear();
    float Far = pCamera->GetFar();

    ImGui::Text("Near");
    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
    if (ImGui::DragFloat("##CameraNear", &Near, 1.f))
    {
        if (Near >= Far)
            Near = Far - 10.f;

        if (Near < 1.f)
            Near = 1.f;

        pCamera->SetNear(Near);
    }

    //! Far
    ImGui::Text("Far");
    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);
    if (ImGui::DragFloat("##CameraFar", &Far, 1.f))
    {
        if (Far <= Near)
            Far = Near + 10.f;

        if (Far < 2.f)
            Far = 2.f;

        pCamera->SetFar(Far);
    }

	//! Camera Priority
	ImGui::Text("Camera Priority");
    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

    // Camera Priority 리스트 이름 보여주기
    vector<string> vecCamName; // 이름 담는 곳.
    for (size_t i = 0; i < vecCam.size(); ++i)
    {
        char buffer[256] = {};
        sprintf_s(buffer, 256, "Priority %d : ", i);
        string Name = buffer;

        if (nullptr == vecCam[i])
            vecCamName.push_back(Name + "None");
        else
            vecCamName.push_back(Name + ToString(vecCam[i]->GetOwner()->GetName()));
    }

    ImGui::SameLine(startOffset);
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

    // Priority 세팅
    int iPriority = pCamera->GetCameraPriority();
    ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

    if (ImGui::InputScalar("##CameraPriority", ImGuiDataType_S64, &iPriority, NULL, NULL, "%d"))
    {
        int prevPriority = pCamera->GetCameraPriority(); // 기존Priority값

        // 변경하려는 카메라 우선순위 값이
        // 이미 다른 카메라의 우선순위 값인지
        // 카메라 GO들을 찾아 확인
        vector<CGameObject*> vecCamGOs;
        CUR_LEVEL->FindGOByComponent(COMPONENT_TYPE::CAMERA, vecCamGOs);

        // 이미 바꿀 값을 우선순위로 들고 있는 카메라 GO가 있었다면?
        // 내 기존값을 그 카메라에게 세팅
        // this는 바꿀 값으로 세팅
        // == 스왑
        for (size_t i = 0; i < vecCamGOs.size(); ++i)
        {
            if (iPriority == vecCamGOs[i]->Camera()->GetCameraPriority())
            {
                vecCamGOs[i]->Camera()->SetCameraPriority(prevPriority);
                break;
            }
        }
        pCamera->SetCameraPriority(iPriority);
    }

    //! Layer Render Active Check
    if (ImGui::TreeNode("Layer Render Active Check"))
    {
        CLevel* pLevel = CUR_LEVEL;
        vector<string> LayerNames;

        // 리스트에 Layer 이름 세팅
        for (int i = 0; i < 32; ++i)
        {
            char buffer[256] = {};
            sprintf_s(buffer, 256, "%d : ", i);
            string Name = buffer + ToString(pLevel->GetLayer(i)->GetName());

            if (L"" == pLevel->GetLayer(i)->GetName())
                LayerNames.push_back(Name + "Layer No Named.");
 
            else
                LayerNames.push_back(Name);
        }

        // LayerCheck 변수 비트마스킹해서 활성화 확인하고 값 다시 세팅
        ImGuiMultiSelectFlags flags = ImGuiMultiSelectFlags_NoAutoSelect | ImGuiMultiSelectFlags_NoAutoClear | ImGuiMultiSelectFlags_ClearOnEscape;
        bool bits[32] = {};
        UINT pCheck = pCamera->GetLayerRenderActive();

        ImGui::BeginMultiSelect(flags, -1, 32);
        for (int i = 0; i < 32; i++)
        {
            bits[i] = (pCheck >> i) & 1;   // i번째 비트가 1이면 true
            ImGui::Checkbox(LayerNames[i].c_str(), &bits[i]);
            pCamera->LayerRenderActive(i, bits[i]);
        }
        ImGui::EndMultiSelect();

        ImGui::TreePop();
    }
}



// ========================================================
// Level의 Camera Priority를 모두 보여주는 콤보 박스였음.
// ========================================================
//// Combo Prev Value 세팅
//string strCurCamName;
//char buffer[256] = {};
//sprintf_s(buffer, 256, "%d : ", pCamera->GetCameraPriority());
//strCurCamName = buffer;
//strCurCamName += ToString(pCamera->GetOwner()->GetName());

//// Combo 세팅
//ImGui::Text("");
//ImGui::SameLine(startOffset);
//ImGui::SetNextItemWidth(windowFullSizeX - startOffset);

//if (ImGui::BeginCombo("##RegisteredCamera", strCurCamName.c_str()))
//{
//    for (size_t i = 0; i < vecCamName.size(); ++i)
//    {
//        const bool is_selected = strCurCamName == vecCamName[i];
//        if (ImGui::Selectable(vecCamName[i].c_str(), is_selected))
//        {
//            int a = 0;
//        }
//    }
//    ImGui::EndCombo();
//}