#include "Managers/EventManager.hpp"

#include <SDL.h>

bool EventManager::s_close_app_asked = false;
EventManager::EventState<Event::MouseButtonEvent> EventManager::s_mouse_button_down = {};
EventManager::EventState<Event::MouseButtonEvent> EventManager::s_mouse_button_up = {};

namespace
{
    Mouse::Button from_sdl_to_mouse_button(const uint8_t button)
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
}

void EventManager::poll_events()
{
    s_mouse_button_down.set(false);
    s_mouse_button_up.set(false);

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            s_close_app_asked = true;
            break;
        case SDL_MOUSEBUTTONDOWN:
            s_mouse_button_down.set(true, {
                .button= from_sdl_to_mouse_button(event.button.button),
                .x= event.button.x,
                .y= event.button.y
            });
            break;
        case SDL_MOUSEBUTTONUP:
            s_mouse_button_up.set(true, { 
                .button= from_sdl_to_mouse_button(event.button.button),
                .x= event.button.x,
                .y= event.button.y
            });
            break;
        }
    }
}

bool EventManager::close_app_asked()
{
    return s_close_app_asked;
}

bool EventManager::is_mouse_button_down(Event& event)
{
    return s_mouse_button_down.get(event);
}

bool EventManager::is_mouse_button_up(Event& event)
{
    return s_mouse_button_up.get(event);
}
