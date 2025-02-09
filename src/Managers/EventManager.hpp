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

    static bool s_close_app_asked;
    static bool s_mouse_button_down;
    static Event::MouseButtonEvent s_mouse_button_down_event;
    static bool s_mouse_button_up;
    static Event::MouseButtonEvent s_mouse_button_up_event;

    friend class Game;
};

#endif // PROJECT_EVENT_MANAGER_HPP