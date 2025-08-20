#include "pch.h"
#include "ListUI.h"

ListUI::ListUI()
	: EditorUI("List", "##List")
    , m_ClickedIdx(-1)
{
}

ListUI::~ListUI()
{
}

void ListUI::render_tick()
{

    // 현재 Begin으로 열린 창의 영역(창 크기 아님)만큼의 크기를 가져오는 함수
    // ImVec2 vRegion = ImGui::GetWindowContentRegionMax();
    
    //const char* arr[5] = { "qqq", "www", "eee", "rrr", "ttt" };

    // -FLT_MIN 는 현재 Begin으로 열린 창의 폭에 맞춰 자동 확장한 크기를 가져올 수 있음.
    if (ImGui::BeginListBox("##ListBox", ImVec2(-FLT_MIN, -FLT_MIN)))
    {
        for (int i = 0; i < m_vecList.size(); ++i)
        {
            bool bSelected = (i == m_ClickedIdx);

            if (ImGui::Selectable(m_vecList[i].c_str(), bSelected))
            {
                m_ClickedIdx = i;
            }

            // Item을 더블클릭 했을 때
            if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) // == 더블클릭
            {
                if ((nullptr != m_Inst) && (nullptr != m_Delegate))
                {
                    (m_Inst->*m_Delegate)((DWORD_PTR)&m_vecList[m_ClickedIdx]);
                }

                // 할 일이 끝나면 List 비활성화
                SetActive(false);
            }
        }

        ImGui::EndListBox();
    }
}

void ListUI::DeActivate()
{
    // 초기화
    m_vecList.clear();
    m_ClickedIdx = -1;

    m_Inst = nullptr;
    m_Delegate = nullptr;

    SetModal(false);
}