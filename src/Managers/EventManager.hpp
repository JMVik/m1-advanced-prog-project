#ifndef PROJECT_EVENT_MANAGER_HPP
#define PROJECT_EVENT_MANAGER_HPP

#include "Event.hpp"

class EventManager
{
public:
    EventManager() = delete;

    static bool close_app_asked();
    static bool is_mouse_button_down(Event& event);
    static bool is_mouse_button_up(Event& event);

private:
    static void poll_events();

    template<class EventType>
    class EventState
    {
    public:
        void set(bool state, const EventType& event = {});
        [[nodiscard]] bool get(Event& event) const;

    private:
        bool m_state = false;
        EventType m_event = {};
    };

    static bool s_close_app_asked;
    static EventState<Event::MouseButtonEvent> s_mouse_button_down;
    static EventState<Event::MouseButtonEvent> s_mouse_button_up;

    friend class Game;
};

#include "Managers/EventManager.inl"

#endif // PROJECT_EVENT_MANAGER_HPP