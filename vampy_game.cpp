#include "pre_compiled_header.h"
#include "Renderer.h"
#include "vampy_game.h"

using namespace D2D1;
using namespace Microsoft::WRL;

#define MAKE_NAME(name) L"" #name,
const wchar_t* const kSpriteNames[] = {SPRITE_LIST(MAKE_NAME)};
#undef MAKE_NAME

static_assert(std::size(kSpriteNames) == kCount);

std::array<SpriteData, kCount> g_sprites;

void VampyGame::loop() { 

  D2D1_RECT_F dest_rect = {0,0,1920,1080};
  D2DRenderer::Get().DrawBitmap(g_sprites[k_PLACEHOLDER_result].bitmap.Get(),
                                dest_rect);
}
