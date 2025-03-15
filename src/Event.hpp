#ifndef PROJECT_EVENT_HPP
#define PROJECT_EVENT_HPP

#include "Inputs/Mouse.hpp"
#include "Inputs/Keyboard.hpp"

#include <variant>

class Event
{
public:
    struct MouseButton
    {
        Mouse::Button button;
        int x;
        int y;
    };

    struct MouseWheel
    {
        int vertical_delta;
        int horizontal_delta;
    };

    struct KeyPressed
    {
        Keyboard::Key key;
    };

    template<typename T> T& get();
    template<typename T> void reset();

private:
    std::variant<
        MouseButton,
        MouseWheel,
        KeyPressed
    > m_data;

    template <typename T, typename... Ts>
    [[nodiscard]] static constexpr bool is_in_parameter_pack(const std::variant<Ts...>*)
    {
        return std::disjunction_v<std::is_same<T, Ts>...>;
    }

    template<typename T>
    static constexpr bool is_event_subtype = is_in_parameter_pack<T>(static_cast<decltype(&m_data)>(nullptr));
};

#include "Event.inl"

#endif // PROJECT_EVENT_HPP