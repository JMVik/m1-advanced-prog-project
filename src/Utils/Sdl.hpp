#ifndef PROJECT_SDL_GRAPHICS_HPP
#define PROJECT_SDL_GRAPHICS_HPP

#include <SDL.h>
#include <SDL_ttf.h>

#include "Inputs/Keyboard.hpp"
#include "Inputs/Mouse.hpp"

namespace sdl
{
    inline SDL_Renderer* g_renderer;
    inline SDL_Window* g_window;
    inline TTF_Font* g_font;
    inline SDL_Texture* g_texture;

    bool init();
    void quit();

    Keyboard::Key from_sdl_to_keyboard_key(SDL_Scancode key);
    Mouse::Button from_sdl_to_mouse_button(Uint8 button);
    SDL_Scancode from_keyboard_key_to_sdl(Keyboard::Key key);
    Uint8 from_mouse_button_to_sdl(Mouse::Button button);

} // namespace sdl

#endif // PROJECT_SDL_GRAPHICS_HPP