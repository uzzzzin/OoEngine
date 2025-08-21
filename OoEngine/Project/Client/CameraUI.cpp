#include "pch.h"
#include "CameraUI.h"

#include <Engine/CRenderMgr.h>
#include <Engine/CCamera.h>

CameraUI::CameraUI()
	: ComponentUI("Camera", "##CameraUI", COMPONENT_TYPE::CAMERA)
{
}

CameraUI::~CameraUI()
{
}

void CameraUI::render_tick()
{
	CCamera* pCamera = GetTarget()->Camera();

	PROJ_TYPE ProjType = pCamera->GetProjType();
	int type = int(ProjType);
    vector<CCamera*>& vecCam = CRenderMgr::GetInst()->GetRegisteredCamera();   

	//! Projection Type
	ImGui::Text("Projection Type  ");

	ImGui::SameLine();
	if (ImGui::RadioButton("ORTHOGRAPHIC", &type, 0))
		pCamera->SetProjType((PROJ_TYPE)type);

	ImGui::SameLine();
    if(ImGui::RadioButton("PERSPECTIVE", &type, 1))
		pCamera->SetProjType((PROJ_TYPE)type);

	//! Camera Priority
	ImGui::Text("Camera Priority  ");
    ImGui::SameLine();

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

    ImGui::SameLine();

    // Priority 세팅
    int iPriority = pCamera->GetCameraPriority();
    ImGui::SetNextItemWidth(35);
    if (ImGui::InputScalar("##CameraPriority", ImGuiDataType_S64, &iPriority, NULL, NULL, "%d"))
    {
        if (iPriority >= vecCam.size()) // 새로운 인덱스 지정
        {
            int CurPriority = pCamera->GetCameraPriority();
            vecCam[CurPriority] = nullptr;
            pCamera->SetCameraPriority(iPriority);
        }
        else
        {
            // 원래 마련된 인덱스에 지정
            if (nullptr != vecCam[iPriority]) // 이미 값이 있음.
            {
                ImGui::SetTooltip("해당 인덱스에 이미 지정된 카메라가 있습니다. 세팅 실패");
            }
            else
            {
                int CurPriority = pCamera->GetCameraPriority();
                vecCam[CurPriority] = nullptr;
                pCamera->SetCameraPriority(iPriority);
            }
        }
    }

    // Combo Prev Value 세팅
    string strCurCamName;
    char buffer[256] = {};
    sprintf_s(buffer, 256, "%d : ", pCamera->GetCameraPriority());
    strCurCamName = buffer;
    strCurCamName += ToString(pCamera->GetOwner()->GetName());

    // Combo 세팅
    ImGui::SameLine();
    ImGui::SetNextItemWidth(175);
    if (ImGui::BeginCombo("##RegisteredCamera", strCurCamName.c_str(), 0))
    {
        for (size_t i = 0; i < vecCamName.size(); ++i)
        {
            const bool is_selected = strCurCamName == vecCamName[i];
            if (ImGui::Selectable(vecCamName[i].c_str(), is_selected))
            {
                int a = 0;
            }
        }
        ImGui::EndCombo();
    }
}