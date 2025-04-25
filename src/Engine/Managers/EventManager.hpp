#ifndef ENGINE_EVENT_MANAGER_HPP
#define ENGINE_EVENT_MANAGER_HPP

#include <functional>
#include <memory>

#include "Engine/Events/Event.hpp"

class EventManager
{
public:
    EventManager();

    static bool close_app_asked();
    static void close_window();
    static void register_on_window_enter_event(std::function<void()> callback);
    static void register_on_window_leave_event(std::function<void()> callback);
    static void register_on_key_press_event(std::function<void(Event::KeyboardButton)> callback);

    using UP = std::unique_ptr<EventManager>;

private:
    void poll_events();

    bool m_close_app_asked = false;
    std::vector<std::function<void()>> m_on_window_enter_events;
    std::vector<std::function<void()>> m_on_window_leave_events;
    std::vector<std::function<void(Event::KeyboardButton)>> m_on_key_press_events;

    static EventManager* s_instance;
    friend class Game;
};

#endif // ENGINE_EVENT_MANAGER_HPP