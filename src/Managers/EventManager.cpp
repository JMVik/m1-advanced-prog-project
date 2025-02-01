#include "EventManager.hpp"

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
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            m_closeAppAsked = true;
            break;
        default:
            break;
        }
    }
}

bool EventManager::CloseAppAsked()
{
    return s_instance->m_closeAppAsked;
}