#include "Utils/Sdl.hpp"

#include "Utils/Logs.hpp"

#include <SDL_image.h>

#define macro_str(s) #s
#define macro_xstr(s) macro_str(s)
#define RES_PATH std::string(macro_xstr(DEF_RES_PATH))
#define FONT_PATH (RES_PATH + "/fonts/PixelifySans-regular.ttf")
#define HEX_TILE_PATH (RES_PATH + "/imgs/hex_tiles.png")

namespace sdl
{
    namespace
    {
        bool g_is_init = false;
    }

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

        g_font = TTF_OpenFont(FONT_PATH.c_str(), 24);
        if (g_font == nullptr)
        {
            logs::error("TTF_OpenFont failed: {}", TTF_GetError());
            return false;
        }

        constexpr int flags = IMG_INIT_PNG | IMG_INIT_JPG;
        if (IMG_Init(flags) != flags)
        {
            logs::error("IMG_Init failed: {}", IMG_GetError());
            return false;
        }

        g_texture = IMG_LoadTexture(g_renderer, HEX_TILE_PATH.c_str());
        if (g_texture == nullptr)
        {
            logs::error("IMG_LoadTexture failed: {}", IMG_GetError());
            return false;
        }

        g_is_init = true;
        return true;
    }

    void quit()
    {
        SDL_DestroyTexture(g_texture);
        IMG_Quit();
        TTF_CloseFont(g_font);
        TTF_Quit();
        SDL_DestroyRenderer(g_renderer);
        SDL_DestroyWindow(g_window);
        SDL_Quit();
        g_is_init = false;
    }
} // namespace sdl