#ifndef ENGINE_EVENT_MANAGER_HPP
#define ENGINE_EVENT_MANAGER_HPP

#include <memory>

class EventManager
{
public:
    EventManager();

    static bool close_app_asked();
    static void close_window();

    void poll_events();

    using UP = std::unique_ptr<EventManager>;

private:
    bool m_close_app_asked = false;

    static EventManager* s_instance;
};

#endif // ENGINE_EVENT_MANAGER_HPP