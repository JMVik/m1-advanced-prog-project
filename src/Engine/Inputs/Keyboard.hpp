#ifndef ENGINE_KEYBOARD_HPP
#define ENGINE_KEYBOARD_HPP

#include <cstdint>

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
        L_Alt,
        R_Alt,
        L_Ctrl,
        R_Ctrl,
        Escape,
        Backspace,
    };

    static bool is_key_pressed(Key key);
};

#endif // ENGINE_KEYBOARD_HPP