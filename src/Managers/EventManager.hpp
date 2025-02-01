#ifndef PROJECT_EVENT_MANAGER_HPP
#define PROJECT_EVENT_MANAGER_HPP

#include <memory>

#include "Event.hpp"

class EventManager
{
public:
    static bool CloseAppAsked();
    static bool IsMouseButtonDown(Event& event);

    using UP = std::unique_ptr<EventManager>;

private:
    EventManager();

    void pollEvents();

    static EventManager* s_instance;

    bool m_closeAppAsked = false;
    bool m_mouseButtonDown = false;
    Event m_mouseButtonEvent;

    friend class Game;
};

#endif // PROJECT_EVENT_MANAGER_HPP