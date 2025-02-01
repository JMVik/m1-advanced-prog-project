#ifndef PROJECT_EVENT_MANAGER_HPP
#define PROJECT_EVENT_MANAGER_HPP

#include <memory>

class EventManager
{
public:
    static bool CloseAppAsked();

    using UP = std::unique_ptr<EventManager>;

private:
    EventManager();

    void pollEvents();

    static EventManager* s_instance;

    bool m_closeAppAsked = false;

    friend class Game;
};

#endif // PROJECT_EVENT_MANAGER_HPP