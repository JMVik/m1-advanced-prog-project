#ifndef ENGINE_EVENT_MANAGER_HPP
#define ENGINE_EVENT_MANAGER_HPP

#include <memory>

class EventManager
{
public:
    static bool close_app_asked();

    using UP = std::unique_ptr<EventManager>;

private:
    EventManager();

    void poll_events();

    bool m_close_app_asked = false;

    static EventManager* s_instance;
    friend class Konkr;
};

#endif // ENGINE_EVENT_MANAGER_HPP