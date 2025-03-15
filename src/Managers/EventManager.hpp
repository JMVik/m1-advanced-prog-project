#ifndef PROJECT_EVENT_MANAGER_HPP
#define PROJECT_EVENT_MANAGER_HPP

#include <memory>

#include "Event.hpp"

class EventManager
{
public:
    static bool close_app_asked();
    static bool is_mouse_button_down(Event& event);
    static bool is_mouse_button_up(Event& event);
    static bool mouse_wheel_scrolled(Event& event);
    static bool is_key_pressed(Event& event, Keyboard::Key key);

    using UP = std::unique_ptr<EventManager>;

private:
    EventManager();

    void poll_events();

    template<class EventType>
    class EventState
    {
    public:
        void set(bool state, const EventType& event = {});
        [[nodiscard]] bool get(Event& event) const;

    private:
        bool m_state = false;
        EventType m_event{};
    };

    bool m_close_app_asked = false;
    EventState<Event::MouseButton> m_mouse_button_down{};
    EventState<Event::MouseButton> m_mouse_button_up{};
    EventState<Event::MouseWheel> m_mouse_wheel{};
    EventState<Event::KeyPressed> m_key_pressed{};

    static EventManager* s_instance;
    friend class Game;
};

#include "Managers/EventManager.inl"

#endif // PROJECT_EVENT_MANAGER_HPP