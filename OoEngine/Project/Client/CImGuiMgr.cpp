#include "pch.h"
#include "CImGuiMgr.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_win32.h"
#include "ImGui/imgui_impl_dx11.h"

#include <Engine/CDevice.h>
#include <Engine/CKeyMgr.h>
#include <Engine/CPathMgr.h>

#include "Inspector.h"
#include "ListUI.h"
#include "ContentUI.h"
#include "OutlinerUI.h"
#include "MenuUI.h"
#include "ParamUI.h"
#include "DynamicMtrlSetting.h"

#include "TileMapEditor.h"
#include "TileView.h"
#include "AtlasView.h"
#include "TileMapDetail.h"

#include "AtlasMaker.h"

#include "Anim2DEditor.h"
#include "Anim2DAtlasBrowser.h"
#include "Anim2DTimeline.h"
#include "Anim2DPreview.h"

#include "GraphicsShaderEditor.h"

CImGuiMgr::CImGuiMgr()
    : m_hMainWnd(nullptr)
    , m_bDemo(false)
    , m_hndNotify(nullptr)
{

}

CImGuiMgr::~CImGuiMgr()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    Delete_Map(m_MapEditorUI);
}

int CImGuiMgr::init(HWND _hWnd)
{
    m_hMainWnd = _hWnd;

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows
    //io.ConfigViewportsNoAutoMerge = true;
    //io.ConfigViewportsNoTaskBarIcon = true;
    //io.ConfigViewportsNoDefaultParent = true;
    //io.ConfigDockingAlwaysTabBar = true;
    //io.ConfigDockingTransparentPayload = true;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle& style = ImGui::GetStyle();
    //style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    //style.FontScaleDpi = main_scale;        // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this unnecessary. We leave both here for documentation purpose)
    io.ConfigDpiScaleFonts = true;          // [Experimental] Automatically overwrite style.FontScaleDpi in Begin() when Monitor DPI changes. This will scale fonts but _NOT_ scale sizes/padding for now.
    io.ConfigDpiScaleViewports = true;      // [Experimental] Scale Dear ImGui and Platform Windows when Monitor DPI changes.

    // When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        style.WindowRounding = 0.0f; // 팝아웃 창 모서리 둥글림 제거
        style.Colors[ImGuiCol_WindowBg].w = 1.0f; // 알파 1.0(투명 이슈 방지)
    }

    // Setup Platform/Renderer backends
    if (!ImGui_ImplWin32_Init(_hWnd))
        return E_FAIL;

    if (!ImGui_ImplDX11_Init(DEVICE, CONTEXT))
        return E_FAIL;


    // 폰트 변경하기!
    // 기존 기본 폰트는 쓰지 않음
    io.Fonts->Clear();

    // 폰트 등록
    string path = ToString(CPathMgr::GetContentPath());
    path += "font\\Pretendard-SemiBold.ttf"; //path += "font\\dulgi.ttf";
    io.Fonts->AddFontFromFileTTF(path.c_str(), 17.0f, nullptr, io.Fonts->GetGlyphRangesKorean());

    // 로드한 폰트를 텍스처로 빌드
    io.Fonts->Build();

    CreateEditorUI();

    // Contents 폴더 감시 등록
    wstring strContentPath = CPathMgr::GetContentPath();
    m_hndNotify = FindFirstChangeNotification(strContentPath.c_str(), true, 
                   FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME
                   | FILE_ACTION_ADDED | FILE_ACTION_REMOVED);


    // ImGui Color 변경
    ImVec4* colors = style.Colors;
    ImVec4 redd = ImVec4(1.f, 0.f, 0.f, 1.f);
   
    // 배경
    colors[ImGuiCol_WindowBg] = ImVec4(0.00f, 0.02f, 0.00f, 1.0f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.1f, 0.05f, 1.0f);

    // 헤더
    colors[ImGuiCol_Header] = ImVec4(0.15f, 0.27f, 0.15f, 1.0f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.50f, 0.35f, 1.0f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.45f, 0.6f, 0.45f, 1.0f);

    // 메뉴바
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.15f, 0.27f, 0.15f, 1.0f);//ImVec4(0.05f, 0.1f, 0.05f, 1.0f);//ImVec4(0.10f, 0.18f, 0.10f, 1.0f);

    // 탭
    colors[ImGuiCol_TabSelectedOverline] = ImVec4(0.35f, 0.50f, 0.35f, 1.0f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.45f, 0.60f, 0.45f, 1.0f);
    colors[ImGuiCol_TabActive] = ImVec4(0.25f, 0.40f, 0.25f, 1.0f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.25f, 0.40f, 0.25f, 1.0f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.10f, 0.18f, 0.10f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.35f, 0.50f, 0.35f, 1.0f);

    // 요소 배경
    colors[ImGuiCol_FrameBg] = ImVec4(0.08f, 0.20f, 0.08f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.15f, 0.30f, 0.15f, 1.0f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.40f, 0.25f, 1.0f);

    // 버튼류
    colors[ImGuiCol_Button] = ImVec4(0.15f, 0.30f, 0.15f, 1.0f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.40f, 0.20f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.25f, 0.40f, 0.25f, 1.0f);

    // 체크박스/라디오
    colors[ImGuiCol_CheckMark] = ImVec4(0.50f, 0.75f, 0.50f, 1.0f);

    // 텍스트
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.30f, 0.6f, 0.30f, 0.6f);

    // Drag/Drop
    colors[ImGuiCol_DragDropTarget] = ImVec4(0.75f, 0.95f, 0.75f, 1.0f);

    // 도킹 미리보기(파란 박스 가이드)
    colors[ImGuiCol_DockingPreview] = ImVec4(0.15f, 0.27f, 0.15f, 1.0f);

    // 도킹 노드/윈도우 테두리
    colors[ImGuiCol_Border] = ImVec4(0.25f, 0.25f, 0.25f, 1.0f);

    // 창 리사이즈 모서리/테두리 색 변경
   colors[ImGuiCol_ResizeGrip] = ImVec4(0.15f, 0.27f, 0.15f, 1.0f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.45f, 0.60f, 0.45f, 1.0f);// hover
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.45f, 0.60f, 0.45f, 1.0f); // 드래그 중

    return S_OK;
}

void CImGuiMgr::tick()
{
    // Start the Dear ImGui frame
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    // 메인 뷰포트 전체를 도킹 영역으로
    ImGuiID dockspace_id = ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), 
        ImGuiDockNodeFlags_PassthruCentralNode, nullptr);

    // ParamUI ID 리셋
    ParamUI::ResetParamUIID();

    // ImGui Demo창 껐켜
    if (KEY_TAP(KEY::L) && KEY_PRESSED(KEY::LSHIFT)) { m_bDemo ? m_bDemo = false : m_bDemo = true; }
    if (m_bDemo) { ImGui::ShowDemoWindow(); }

    for (const auto& pair : m_MapEditorUI)
    {
        if (true == pair.second->IsActive())
        {
            // 활성화 시에만 tick
            pair.second->tick();
        }
    }

    // Rendering
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    // Update and Render additional Platform Windows (멀티 뷰포트 처리)
    if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
    }

    // Contents 폴더 Notify 확인
    ObserveContentFolder();
}

void CImGuiMgr::CreateEditorUI()
{
    EditorUI* pUI = nullptr;

    pUI = new Inspector;
    pUI->SetActive(true);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new ListUI;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new ContentUI;
    pUI->SetActive(true);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new OutlinerUI;
    pUI->SetActive(true);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new MenuUI;
    pUI->SetActive(true);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new DynamicMtrlSetting;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    // TileMap Editor ======================================================
    pUI = new TileView;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new AtlasView;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new TileMapDetail;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new TileMapEditor;
    pUI->SetActive(false);
    pUI->SetMenu(true);
    //pUI->SetMove(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));
    
    // Atlas Maker ======================================================
    pUI = new AtlasMaker;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    // Anim2D Editor ======================================================
    pUI = new Anim2DAtlasBrowser;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new Anim2DTimeline;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new Anim2DPreview;
    pUI->SetActive(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new Anim2DEditor;
    pUI->SetActive(false);
    pUI->SetMenu(true);
    //pUI->SetMove(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));

    pUI = new GraphicsShaderEditor;
    pUI->SetActive(true);
    pUI->SetMenu(false);
    m_MapEditorUI.insert(make_pair(pUI->GetTitle(), pUI));
}

void CImGuiMgr::ObserveContentFolder()
{
    DWORD dwWaitStatus = WaitForSingleObject(m_hndNotify, 0);

    // 변경점이 있을 때
    if (WAIT_OBJECT_0 == dwWaitStatus)
    {
        ContentUI* pContentUI = FindEditorUI<ContentUI>("Content");
        pContentUI->ReloadContent();
        pContentUI->UpdateContent();

        FindNextChangeNotification(m_hndNotify); // 다시 일하라고 시키기
    }
}
