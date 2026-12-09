#include "pre_compiled_header.h"
#include "Renderer.h"
#include "vampy_game.h"

using namespace D2D1;

void VampyGame::loop() { 
	D2DRenderer::Get().DrawCircle(1000, 500, 100, ColorF::DarkRed);
}
