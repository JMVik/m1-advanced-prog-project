#ifndef ENGINE_EVENT_MANAGER_HPP
#define ENGINE_EVENT_MANAGER_HPP

#include <functional>
#include <memory>

class EventManager
{
public:
    EventManager();

    static bool close_app_asked();
    static void close_window();
    static void register_on_window_enter_event(std::function<void()> callback);
    static void register_on_window_leave_event(std::function<void()> callback);

    void poll_events();

    using UP = std::unique_ptr<EventManager>;

private:
    bool m_close_app_asked = false;
    std::function<void()> m_on_window_enter_event = nullptr;
    std::function<void()> m_on_window_leave_event = nullptr;

    static EventManager* s_instance;
};

#endif // ENGINE_EVENT_MANAGER_HPP