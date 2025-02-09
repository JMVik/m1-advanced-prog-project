#ifndef PROJECT_MOUSE_HPP
#define PROJECT_MOUSE_HPP

#include "Math/Vector2.hpp"

class Mouse
{
public:
    Mouse() = delete;

    enum Button
    {
        NotRecognized,
        Left,
        Right,
        Middle
    };

    static bool is_button_down(Button button);
    static Vector2i get_position();
};

#endif // PROJECT_MOUSE_HPP