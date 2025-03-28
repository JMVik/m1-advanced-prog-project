#include "Utils/Sdl.hpp"

#include "Utils/Logs.hpp"

#include <SDL_image.h>

#define macro_str(s) #s
#define macro_xstr(s) macro_str(s)
#define RES_PATH std::string(macro_xstr(DEF_RES_PATH))
#define FONT_PATH (RES_PATH + "/fonts/PixelifySans-regular.ttf")
#define HEX_TILE_PATH (RES_PATH + "/imgs/hex_tiles.png")

namespace
{
    bool g_is_init = false;
}

bool sdl::init()
{
    if (g_is_init)
        return true;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        logs::error("SDL_Init failed: {}", SDL_GetError());
        return false;
    }

    g_window = SDL_CreateWindow("Konkr", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_RESIZABLE);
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

void sdl::quit()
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


Keyboard::Key sdl::from_sdl_to_keyboard_key(const SDL_Scancode key)
{
    switch (key)
    {
    case SDL_SCANCODE_A:
        return Keyboard::Key::A;
    case SDL_SCANCODE_B:
        return Keyboard::Key::B;
    case SDL_SCANCODE_C:
        return Keyboard::Key::C;
    case SDL_SCANCODE_D:
        return Keyboard::Key::D;
    case SDL_SCANCODE_E:
        return Keyboard::Key::E;
    case SDL_SCANCODE_F:
        return Keyboard::Key::F;
    case SDL_SCANCODE_G:
        return Keyboard::Key::G;
    case SDL_SCANCODE_H:
        return Keyboard::Key::H;
    case SDL_SCANCODE_I:
        return Keyboard::Key::I;
    case SDL_SCANCODE_J:
        return Keyboard::Key::J;
    case SDL_SCANCODE_K:
        return Keyboard::Key::K;
    case SDL_SCANCODE_L:
        return Keyboard::Key::L;
    case SDL_SCANCODE_M:
        return Keyboard::Key::M;
    case SDL_SCANCODE_N:
        return Keyboard::Key::N;
    case SDL_SCANCODE_O:
        return Keyboard::Key::O;
    case SDL_SCANCODE_P:
        return Keyboard::Key::P;
    case SDL_SCANCODE_Q:
        return Keyboard::Key::Q;
    case SDL_SCANCODE_R:
        return Keyboard::Key::R;
    case SDL_SCANCODE_S:
        return Keyboard::Key::S;
    case SDL_SCANCODE_T:
        return Keyboard::Key::T;
    case SDL_SCANCODE_U:
        return Keyboard::Key::U;
    case SDL_SCANCODE_V:
        return Keyboard::Key::V;
    case SDL_SCANCODE_W:
        return Keyboard::Key::W;
    case SDL_SCANCODE_X:
        return Keyboard::Key::X;
    case SDL_SCANCODE_Y:
        return Keyboard::Key::Y;
    case SDL_SCANCODE_Z:
        return Keyboard::Key::Z;
    case SDL_SCANCODE_LEFT:
        return Keyboard::Key::Left;
    case SDL_SCANCODE_RIGHT:
        return Keyboard::Key::Right;
    case SDL_SCANCODE_UP:
        return Keyboard::Key::Up;
    case SDL_SCANCODE_DOWN:
        return Keyboard::Key::Down;
    default:
        return Keyboard::Key::NotRecognized;
    }
}

Mouse::Button sdl::from_sdl_to_mouse_button(const uint8_t button)
{
    switch (button)
    {
    case SDL_BUTTON_LEFT:
        return Mouse::Button::Left;
    case SDL_BUTTON_RIGHT:
        return Mouse::Button::Right;
    case SDL_BUTTON_MIDDLE:
        return Mouse::Button::Middle;
    default:
        return Mouse::Button::NotRecognized;
    }
}

SDL_Scancode sdl::from_keyboard_key_to_sdl(const Keyboard::Key key)
{
    switch (key)
    {
    case Keyboard::Key::A:
        return SDL_SCANCODE_A;
    case Keyboard::Key::B:
        return SDL_SCANCODE_B;
    case Keyboard::Key::C:
        return SDL_SCANCODE_C;
    case Keyboard::Key::D:
        return SDL_SCANCODE_D;
    case Keyboard::Key::E:
        return SDL_SCANCODE_E;
    case Keyboard::Key::F:
        return SDL_SCANCODE_F;
    case Keyboard::Key::G:
        return SDL_SCANCODE_G;
    case Keyboard::Key::H:
        return SDL_SCANCODE_H;
    case Keyboard::Key::I:
        return SDL_SCANCODE_I;
    case Keyboard::Key::J:
        return SDL_SCANCODE_J;
    case Keyboard::Key::K:
        return SDL_SCANCODE_K;
    case Keyboard::Key::L:
        return SDL_SCANCODE_L;
    case Keyboard::Key::M:
        return SDL_SCANCODE_M;
    case Keyboard::Key::N:
        return SDL_SCANCODE_N;
    case Keyboard::Key::O:
        return SDL_SCANCODE_O;
    case Keyboard::Key::P:
        return SDL_SCANCODE_P;
    case Keyboard::Key::Q:
        return SDL_SCANCODE_Q;
    case Keyboard::Key::R:
        return SDL_SCANCODE_R;
    case Keyboard::Key::S:
        return SDL_SCANCODE_S;
    case Keyboard::Key::T:
        return SDL_SCANCODE_T;
    case Keyboard::Key::U:
        return SDL_SCANCODE_U;
    case Keyboard::Key::V:
        return SDL_SCANCODE_V;
    case Keyboard::Key::W:
        return SDL_SCANCODE_W;
    case Keyboard::Key::X:
        return SDL_SCANCODE_X;
    case Keyboard::Key::Y:
        return SDL_SCANCODE_Y;
    case Keyboard::Key::Z:
        return SDL_SCANCODE_Z;
    case Keyboard::Key::Left:
        return SDL_SCANCODE_LEFT;
    case Keyboard::Key::Right:
        return SDL_SCANCODE_RIGHT;
    case Keyboard::Key::Up:
        return SDL_SCANCODE_UP;
    case Keyboard::Key::Down:
        return SDL_SCANCODE_DOWN;
    default:
        return SDL_SCANCODE_UNKNOWN;
    }
}

Uint8 sdl::from_mouse_button_to_sdl(const Mouse::Button button)
{
    switch (button)
    {
    case Mouse::Button::Left:
        return SDL_BUTTON_LEFT;
    case Mouse::Button::Right:
        return SDL_BUTTON_RIGHT;
    case Mouse::Button::Middle:
        return SDL_BUTTON_MIDDLE;
    default:
        return 0;
    }
}
