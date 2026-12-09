#include "pre_compiled_header.h"
#include "Renderer.h"
#include "vampy_game.h"

using namespace D2D1;
using namespace Microsoft::WRL;

std::array<ComPtr<ID2D1Bitmap1>, kCount> g_sprites;

void VampyGame::loop() { 
	D2DRenderer::Get().DrawCircle(1000, 500, 100, ColorF::DarkRed);
  ;

  D2D1_RECT_F dest_rect = {0,0,1920,1080};
  D2DRenderer::Get().DrawBitmap(g_sprites[kTest].Get(), dest_rect);
}
