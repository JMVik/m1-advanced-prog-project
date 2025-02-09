#ifndef PROJECT_SDL_GRAPHICS_HPP
#define PROJECT_SDL_GRAPHICS_HPP

#include <SDL.h>

namespace sdl_graphics
{
    inline SDL_Renderer* g_renderer;
    inline SDL_Window* g_window;

    bool init();
    void quit();

} // namespace sdl_graphics

#endif // PROJECT_SDL_GRAPHICS_HPP