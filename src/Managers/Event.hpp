#ifndef PROJECT_EVENT_HPP
#define PROJECT_EVENT_HPP

enum class MouseButton
{
    Unknown, Left
};

class Event
{
public:
    struct MouseButtonEvent
    {
        MouseButton button;
        int x;
        int y;
    };

    union
    {
        MouseButtonEvent mouseButton;
    };
};

#endif // PROJECT_EVENT_HPP