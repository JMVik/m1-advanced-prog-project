#ifndef PROJECT_KEYBOARD_HPP
#define PROJECT_KEYBOARD_HPP

#include <string>

class Keyboard
{
public:
    Keyboard() = delete;

    enum class Key : std::uint8_t
    {
        NotRecognized,
        A,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Left,
        Right,
        Up,
        Down,
    };

    static bool is_key_pressed(Key key);
};

std::string key_to_string(Keyboard::Key key);

#endif // PROJECT_KEYBOARD_HPP