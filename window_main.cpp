#include "pre_compiled_header.h"
#include "vampy_game.h"

using namespace std;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    LPWSTR lpCmdLine, int nCmdShow) {

    VampyGame vampy_game = VampyGame{};

    vampy_game.CreateWnd(L"VampyClass", L"Vampy", 1920, 1080);

    vampy_game.InitGame();

    vampy_game.RunGame();

    vampy_game.DeleteWnd();

  return 0;
}