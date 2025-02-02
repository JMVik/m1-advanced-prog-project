#ifndef PROJECT_MOUSE_HPP
#define PROJECT_MOUSE_HPP

#include "Math/Vector2.hpp"

class Mouse
{
public:
    enum Button
    {
        NotRecognized,
        Left,
        Right,
        Middle
    };

    static bool IsButtonDown(Button button);
    static Vector2i GetPosition();
};

#endif // PROJECT_MOUSE_HPP