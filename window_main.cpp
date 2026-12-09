#include "pre_compiled_header.h"
#include "game_core.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    LPWSTR lpCmdLine, int nCmdShow) {

    GameCore game_core = GameCore{};
    
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    assert(SUCCEEDED(hr));

    hr = game_core.CreateWnd(L"VampyClass", L"Vampy", 1920, 1080);
    assert(SUCCEEDED(hr));

    game_core.InitGame();

    game_core.RunGame();

    game_core.EndGame();

    game_core.DeleteWnd();

    CoUninitialize(); 

    return 0;
}