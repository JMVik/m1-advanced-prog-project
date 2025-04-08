#ifndef PROJECT_MOUSE_HPP
#define PROJECT_MOUSE_HPP

#include <cstdint>
#include "Math/Math.hpp"

class Mouse
{
public:
    Mouse() = delete;

    enum Button : std::uint8_t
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