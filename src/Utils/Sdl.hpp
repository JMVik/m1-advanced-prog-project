#ifndef PROJECT_SDL_GRAPHICS_HPP
#define PROJECT_SDL_GRAPHICS_HPP

#include <SDL.h>
#include <SDL_ttf.h>

namespace sdl
{
    inline SDL_Renderer* g_renderer;
    inline SDL_Window* g_window;
    inline TTF_Font* g_font;
    inline SDL_Texture* g_texture;

    bool init();
    void quit();

} // namespace sdl

#endif // PROJECT_SDL_GRAPHICS_HPP