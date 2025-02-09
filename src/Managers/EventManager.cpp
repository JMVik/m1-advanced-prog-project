#include "Managers/EventManager.hpp"

#include <cassert>

#include <SDL.h>

bool EventManager::s_close_app_asked = false;
bool EventManager::s_mouse_button_down = false;
Event EventManager::s_mouse_button_event = {};

void EventManager::poll_events()
{
    s_mouse_button_down = false;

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
            s_mouse_button_event.mouse_button.button = event.button.button == SDL_BUTTON_LEFT ? Mouse::Button::Left : Mouse::Button::NotRecognized;
            s_mouse_button_event.mouse_button.x = event.button.x;
            s_mouse_button_event.mouse_button.y = event.button.y;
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
        event.mouse_button.button = s_mouse_button_event.mouse_button.button;
        event.mouse_button.x = s_mouse_button_event.mouse_button.x;
        event.mouse_button.y = s_mouse_button_event.mouse_button.y;
        return true;
    }
    return false;
}
