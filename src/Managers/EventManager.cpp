#include "Managers/EventManager.hpp"

#include <cassert>

#include <SDL.h>

bool EventManager::s_close_app_asked = false;
bool EventManager::s_mouse_button_down = false;
Event::MouseButtonEvent EventManager::s_mouse_button_down_event = {};
bool EventManager::s_mouse_button_up = false;
Event::MouseButtonEvent EventManager::s_mouse_button_up_event = {};

void EventManager::poll_events()
{
    s_mouse_button_down = false;
    s_mouse_button_up = false;

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            s_close_app_asked = true;
            break;
        case SDL_MOUSEBUTTONDOWN:
            s_mouse_button_down = true;
            s_mouse_button_down_event.button = event.button.button == SDL_BUTTON_LEFT ? Mouse::Button::Left : Mouse::Button::NotRecognized;
            s_mouse_button_down_event.x = event.button.x;
            s_mouse_button_down_event.y = event.button.y;
            break;
        case SDL_MOUSEBUTTONUP:
            s_mouse_button_up = true;
            s_mouse_button_up_event.button = event.button.button == SDL_BUTTON_LEFT ? Mouse::Button::Left : Mouse::Button::NotRecognized;
            s_mouse_button_up_event.x = event.button.x;
            s_mouse_button_up_event.y = event.button.y;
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
    if (s_mouse_button_down)
    {
        event.get<Event::MouseButtonEvent>() = s_mouse_button_down_event;
        return true;
    }
    return false;
}

bool EventManager::is_mouse_button_up(Event& event)
{
    if (s_mouse_button_up)
    {
        event.get<Event::MouseButtonEvent>() = s_mouse_button_up_event;
        return true;
    }
    return false;
}
