#include "Managers/WindowManager.hpp"

#include "Utils/Sdl.hpp"

WindowManager* WindowManager::s_instance = nullptr;

WindowManager::WindowManager()
{
    s_instance = this;
}

void WindowManager::clear()
{
    SDL_SetRenderDrawColor(sdl::g_renderer, 0, 0, 0, 255);
    SDL_RenderClear(sdl::g_renderer);
}

void WindowManager::display()
{
    SDL_RenderPresent(sdl::g_renderer);
}
