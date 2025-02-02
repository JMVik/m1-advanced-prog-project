#include "Managers/EventManager.hpp"

#include <cassert>

#include <SDL.h>

EventManager* EventManager::s_instance = nullptr;

EventManager::EventManager()
{
    assert(s_instance == nullptr && "Only one instance of EventManager can be created at a time.");
    s_instance = this;
}

void EventManager::pollEvents()
{
    m_mouseButtonDown = false;

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            m_closeAppAsked = true;
            break;
        case SDL_MOUSEBUTTONDOWN:
            m_mouseButtonDown = true;
            m_mouseButtonEvent.mouseButton.button = event.button.button == SDL_BUTTON_LEFT ? Mouse::Button::Left : Mouse::Button::NotRecognized;
            m_mouseButtonEvent.mouseButton.x = event.button.x;
            m_mouseButtonEvent.mouseButton.y = event.button.y;
            break;
        }
    }
}

bool EventManager::CloseAppAsked()
{
    return s_instance->m_closeAppAsked;
}

bool EventManager::IsMouseButtonDown(Event& event)
{
    if (s_instance->m_mouseButtonDown)
    {
        event.mouseButton.button = s_instance->m_mouseButtonEvent.mouseButton.button;
        event.mouseButton.x = s_instance->m_mouseButtonEvent.mouseButton.x;
        event.mouseButton.y = s_instance->m_mouseButtonEvent.mouseButton.y;
        return true;
    }
    return false;
}
