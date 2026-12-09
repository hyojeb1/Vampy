#include "pre_compiled_header.h"
#include <iostream>
#include <filesystem>
#include <stdexcept>
#include "json.hpp"
#include <fstream>
#include "Renderer.h"

#include "game_core.h"

using namespace std;
using namespace Microsoft::WRL;
using json = nlohmann::json;
   
LRESULT WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
  switch (msg)  // 기본적인 wnd event처리만 하게 함. msg->Input처리는 RUN에서
                // 직접 이루어짐(확장성 땜에)
  {
    case WM_SIZING: {
      RECT* rect = (RECT*)lparam;

      const int Width = 1920;
      const int Height = 1080;

      rect->right = rect->left + Width;
      rect->bottom = rect->top + Height;

      break;
    }

    case WM_DESTROY:
      std::cout << "WM_DESTROY received, exiting..." << std::endl;
      PostQuitMessage(0);
      break;

    default:
      return ::DefWindowProc(hwnd, msg, wparam, lparam);
  }  // switch

  return NULL;
}

/// @brief CreateWnd, CreateWindow가 아닌 이유는, 이미 선언되어 있음.
bool GameCore::CreateWnd(const wchar_t* className, const wchar_t* windowName,
                           int width, int height) {
  WNDCLASSEX wc = {};
  wc.cbSize = sizeof(WNDCLASSEX);
  wc.lpszClassName = className;
  wc.lpfnWndProc = WndProc;                       // 프로시저 등록
  wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;  // ← 여기 스타일 추가

  ATOM classId = 0;
  if (!GetClassInfoEx(HINSTANCE(), className, &wc)) {
    classId = RegisterClassEx(&wc);

    if (0 == classId) return false;
  }

  width_ = width;
  height_ = height;

  RECT rc = {0, 0, width, height};
  // 윈도우 창 만들 때, 설정값 넣는 거.
  AdjustWindowRect(
      &rc, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);

  hwnd_ =
      CreateWindowEx(NULL, MAKEINTATOM(classId), L"", WS_OVERLAPPEDWINDOW,
                     CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left,
                     rc.bottom - rc.top, HWND(), HMENU(), HINSTANCE(), NULL);

  if (NULL == hwnd_) return false;

  ::SetWindowText((HWND)hwnd_, windowName);
  SetWindowLongPtr((HWND)hwnd_, GWLP_USERDATA, (LONG_PTR)this);
  // WinD의 자식 객체인 Core를 가리키는 Pointer-> 이벤트 결과 함수는 해당 포인터
  // (? 이해 못함) 객체에서 실행

  ShowWindow((HWND)hwnd_, SW_SHOW);
  UpdateWindow((HWND)hwnd_);

  return true;
}

/// @brief DeleteWnd, DeleteWindow가 아닌 이유는 CreateWindow랑 맞출려고.
void GameCore::DeleteWnd() {
  if (hwnd_ != NULL) {
    DestroyWindow((HWND)hwnd_);
    hwnd_ = NULL;
  }
}

void GameCore::LoadAssets() {

  wchar_t path[MAX_PATH]{};
  DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
  if (length == 0 || length >= MAX_PATH) {
    throw std::runtime_error("Failed to get executable directory");
  }
  const wstring exe_directory = std::filesystem::path(path).parent_path();

  const wstring sprite_directory = exe_directory + L"\\Resources\\Sprites\\";
  

  for (size_t i = 0; i < kCount; i++) {
    const wstring file_directory = sprite_directory + kSpriteNames[i];

      D2DRenderer::Get().CreateBitmapFromFile(
        (file_directory + L".png").c_str(),
        g_sprites[i].bitmap.ReleaseAndGetAddressOf());



      std::ifstream json_file(file_directory + L".json");

      if (!json_file.is_open()) {
        throw std::runtime_error("Failed to open JSON file");
      }

      json j = json::parse(json_file);
      g_sprites[i].frame_width = j.at("frameWidth");
      g_sprites[i].frame_height = j.at("frameHeight");
      g_sprites[i].columns = j.at("columns");
      g_sprites[i].frame_count = j.at("frameCount");
      g_sprites[i].fps = j.at("fps");
      g_sprites[i].loop = j.at("loop");

  }

}

void GameCore::CleanAssets() { 
    for (size_t i = 0; i < kCount; i++) {
    g_sprites[i].bitmap.Reset();
    }
}

void GameCore::InitGame() {
  timer_ = make_unique<GameTimer>();
  timer_->Reset();
  D2DRenderer::Get().Initialize(hwnd_);

  LoadAssets();


  game_ = make_unique<VampyGame>();
  
}

void GameCore::RunGame() {
  MSG msg = {};

  while (msg.message != WM_QUIT) {
    if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) break;

      // 게임 입력 처리
      if (msg.message == WM_KEYDOWN) {
        switch (msg.wParam) {
          case VK_ESCAPE:
            DeleteWnd();
            break;

          case VK_SPACE:
            // 게임 판정 처리 (임시)
            break;
        }
      }

      // 윈도우 메시지 전달
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    } else {
      timer_->Tick();

      D2DRenderer::Get().RenderBegin();
      game_->loop();
      D2DRenderer::Get().RenderEnd();
    }
  }
}

void GameCore::EndGame() { 
    
  CleanAssets();
  D2DRenderer::Get().Uninitialize(); 
}
