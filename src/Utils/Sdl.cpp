#include "Utils/Sdl.hpp"

#include <SDL_ttf.h>
#include <SDL_image.h>

#include "Utils/Logs.hpp"

namespace sdl
{
    bool g_is_init = false;

    bool init()
    {
        if (g_is_init)
            return true;

        if (SDL_Init(SDL_INIT_VIDEO) < 0)
        {
            logs::error("SDL_Init failed: {}", SDL_GetError());
            return false;
        }

        g_window = SDL_CreateWindow("Konkr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, 0);
        if (g_window == nullptr)
        {
            logs::error("SDL_CreateWindow failed: {}", SDL_GetError());
            return false;
        }

        g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_ACCELERATED);
        if (g_renderer == nullptr)
        {
            logs::error("SDL_CreateRenderer failed: {}", SDL_GetError());
            return false;
        }

        if (TTF_Init() < 0)
        {
            logs::error("TTF_Init failed: {}", TTF_GetError());
            return false;
        }

        if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG)
        {
            logs::error("IMG_Init failed: {}", IMG_GetError());
            return false;
        }

        g_is_init = true;
        return true;
    }

    void quit()
    {
        SDL_DestroyRenderer(g_renderer);
        SDL_DestroyWindow(g_window);
        SDL_Quit();
        TTF_Quit();
        IMG_Quit();
        g_is_init = false;
    }
} // namespace sdl