#include "pch.h"
#include "ListUI.h"

ListUI::ListUI()
	: EditorUI("List", "##List")
    , m_ClickedIdx(0)
{
}

ListUI::~ListUI()
{
}

void ListUI::render_tick()
{

    // 현재 Begin으로 열린 창의 영역(창 크기 아님)만큼의 크기를 가져오는 함수
    // ImVec2 vRegion = ImGui::GetWindowContentRegionMax();
    
    const char* arr[5] = { "qqq", "www", "eee", "rrr", "ttt" };

    // -FLT_MIN 는 현재 Begin으로 열린 창의 폭에 맞춰 자동 확장한 크기를 가져올 수 있음.
    if (ImGui::BeginListBox("##ListBox", ImVec2(-FLT_MIN, -FLT_MIN)))
    {
        for (int i = 0; i < 5; ++i)
        {
            bool bSelected = (i == m_ClickedIdx);

            if (ImGui::Selectable(arr[i], bSelected))
            {
                m_ClickedIdx = i;
            }
        }

        ImGui::EndListBox();
    }
}