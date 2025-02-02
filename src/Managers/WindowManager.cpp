#include "Managers/WindowManager.hpp"

#include <cassert>

WindowManager* WindowManager::s_instance = nullptr;

SDL_Renderer* WindowManager::GetRenderer()
{
    return s_instance->m_renderer;
}

WindowManager::WindowManager(SDL_Window* window, SDL_Renderer* renderer)
    : m_window(window), m_renderer(renderer)
{
    assert(s_instance == nullptr && "Only one instance of WindowManager can be created at a time.");
    s_instance = this;
}
