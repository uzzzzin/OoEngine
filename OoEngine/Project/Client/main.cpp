// Client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//
#include "pch.h"
#include "framework.h"
#include "Client.h"

//#define GAME_RELEASE // 게임 Play용도

#ifdef _DEBUG
#pragma comment(lib, "Engine//Engine_debug.lib")
#else
#pragma comment(lib, "Engine//Engine.lib")
#endif

#ifdef _DEBUG
#pragma comment(lib, "Scripts//Scripts_debug.lib")
#else
#pragma comment(lib, "Scripts//Scripts.lib")
#endif

#ifdef _DEBUG
#pragma comment(lib, "States//States_debug.lib")
#else
#pragma comment(lib, "States//States.lib")
#endif

#define MAX_LOADSTRING 100

#include <Engine/CDevice.h>
#include <Engine/CLevel.h>
#include "CEditorMgr.h"
#include "CTestLevel.h"
#include "CImGuiMgr.h"
#include <ImGui/imgui.h>
#include "CLevelSaveLoad.h"

// 전역 변수:
HINSTANCE hInst;
HWND      hWnd;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

void ReportLiveObjects()
{
#ifdef _DEBUG
    ComPtr<IDXGIDebug> dxgiDebug;

    HRESULT hr = DXGIGetDebugInterface1(0, IID_PPV_ARGS(&dxgiDebug));

    if (FAILED(hr))
    {
        OutputDebugString(L"DXGIGetDebugInterface1 호출 실패\n");
        return;
    }

    //// Live Object 보고 (누수된 객체 출력)
    //dxgiDebug->ReportLiveObjects(DXGI_DEBUG_ALL, DXGI_DEBUG_RLO_DETAIL);

    //dxgiDebug->Release();
#endif
}


int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE; 
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));

    MSG msg;

    // CEngine -> CDevice -> ... 초기화 실패 시, 프로그램 종료
    if (FAILED(CEngine::GetInst()->init(hWnd, Vec2(1920, 1080))))
    {
        MessageBox(nullptr, L"Engine 초기화 실패....", L"Engine 초기화 실패", MB_OK);
        return 0;
    }

    // Prefab SaveLoad를 위한 GO SaveLoad 함수 델리게이트 등록
    CPrefab::SetPrefabSaveFunc(CLevelSaveLoad::SaveGameObject);
    CPrefab::SetPrefabLoadFunc(CLevelSaveLoad::LoadGameObject);

#ifndef GAME_RELEASE
    // Editor 초기화
    CEditorMgr::GetInst()->init();

    //ImGui 초기화
    if (FAILED(CImGuiMgr::GetInst()->init(hWnd)))
    {
        MessageBox(nullptr, L"ImGui 초기화 실패....", L"ImGui 초기화 실패", MB_OK);
        return 0;
    }

    // 임시 레벨 생성
    CTestLevel::CreateTestLevel();
#endif

    // 기본 메시지 루프입니다:
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == msg.message)
                break;

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            // Game Engine
            CEngine::GetInst()->tick();

#ifndef GAME_RELEASE
            // Editor
            CEditorMgr::GetInst()->tick();

            // ImGUi
            CImGuiMgr::GetInst()->tick();
#endif

            // Present
            CDevice::GetInst()->Present();
        }
    }

    return (int) msg.wParam;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = nullptr; // MAKEINTRESOURCEW(IDC_CLIENT);
    wcex.lpszClassName  = L"OoEngine";
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

   hWnd = CreateWindowW(L"OoEngine", L"OoEngine", WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  용도: 주 창의 메시지를 처리합니다.
//
//  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
//  WM_PAINT    - 주 창을 그립니다.
//  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
//
//

// Forward declare message handler from imgui_impl_win32.cpp
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);


LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 메뉴 선택을 구문 분석합니다:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        OutputDebugString(L"냠냠\n");
        ReportLiveObjects();
        OutputDebugString(L"냠냠\n");
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}