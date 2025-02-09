#include "Managers/WindowManager.hpp"

#include "Utils/SdlGraphics.hpp"

void WindowManager::clear()
{
    SDL_SetRenderDrawColor(sdl_graphics::g_renderer, 0, 0, 0, 255);
    SDL_RenderClear(sdl_graphics::g_renderer);
}

void WindowManager::display()
{
    SDL_RenderPresent(sdl_graphics::g_renderer);
}
