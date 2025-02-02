#ifndef PROJECT_EVENT_HPP
#define PROJECT_EVENT_HPP

#include "Inputs/Mouse.hpp"

class Event
{
public:
    struct MouseButtonEvent
    {
        Mouse::Button button;
        int x;
        int y;
    };

    union
    {
        MouseButtonEvent mouseButton;
    };
};

#endif // PROJECT_EVENT_HPP