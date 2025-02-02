#include "Inputs/Mouse.hpp"

#include <SDL.h>

bool Mouse::IsButtonDown(const Button button)
{
    const Uint32 state = SDL_GetMouseState(nullptr, nullptr);
    switch (button)
    {
    case Button::Left:
        return state & SDL_BUTTON(SDL_BUTTON_LEFT);
    case Button::Right:
        return state & SDL_BUTTON(SDL_BUTTON_RIGHT);
    case Button::Middle:
        return state & SDL_BUTTON(SDL_BUTTON_MIDDLE);
    }
    return false;
}

Vector2i Mouse::GetPosition()
{
    int x, y;
    SDL_GetMouseState(&x, &y);
    return { x, y };
}
