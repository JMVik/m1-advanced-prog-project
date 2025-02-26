#ifndef PROJECT_SDL_GRAPHICS_HPP
#define PROJECT_SDL_GRAPHICS_HPP

#include <SDL.h>

namespace sdl
{
    inline SDL_Renderer* g_renderer;
    inline SDL_Window* g_window;

    bool init();
    void quit();

} // namespace sdl

#endif // PROJECT_SDL_GRAPHICS_HPP