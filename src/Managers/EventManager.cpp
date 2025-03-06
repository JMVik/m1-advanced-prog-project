#include "Managers/EventManager.hpp"

#include <SDL.h>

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

EventManager* EventManager::s_instance = nullptr;

EventManager::EventManager()
{
    s_instance = this;
}

void EventManager::poll_events()
{
    m_mouse_button_down.set(false);
    m_mouse_button_up.set(false);

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            m_close_app_asked = true;
            break;
        case SDL_MOUSEBUTTONDOWN:
            m_mouse_button_down.set(true, {
                .button= from_sdl_to_mouse_button(event.button.button),
                .x= event.button.x,
                .y= event.button.y
            });
            break;
        case SDL_MOUSEBUTTONUP:
            m_mouse_button_up.set(true, { 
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
    return s_instance->m_close_app_asked;
}

bool EventManager::is_mouse_button_down(Event& event)
{
    return s_instance->m_mouse_button_down.get(event);
}

bool EventManager::is_mouse_button_up(Event& event)
{
    return s_instance->m_mouse_button_up.get(event);
}
