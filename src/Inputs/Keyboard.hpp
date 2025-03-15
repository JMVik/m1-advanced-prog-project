#ifndef PROJECT_KEYBOARD_HPP
#define PROJECT_KEYBOARD_HPP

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
};

#endif // PROJECT_KEYBOARD_HPP