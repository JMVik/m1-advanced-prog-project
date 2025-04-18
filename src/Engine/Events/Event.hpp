#ifndef ENGINE_EVENT_HPP
#define ENGINE_EVENT_HPP

#include "Engine/Math/Math.hpp"
#include "Engine/Inputs/Mouse.hpp"
#include "Engine/Inputs/Keyboard.hpp"

#include <variant>

class Event
{
public:
    Event() = default;
    template<typename T> explicit Event(T data);

    enum class State : std::uint8_t
    {
        Pressed,
        Released
    };

    struct MouseButton
    {
        Mouse::Button button;
        State state;
        Vector2i position;
    };

    struct MouseWheel
    {
        int vertical_delta;
        int horizontal_delta;
    };

    struct MouseMove
    {
        Vector2i position;
    };

    struct KeyboardButton
    {
        Keyboard::Key key;
        State state;
    };

    struct WindowResize
    {
        Vector2i size;
    };

    template<typename T> [[nodiscard]] constexpr bool is() const { return std::holds_alternative<T>(m_data); }
    template<typename T> const T& get() const;
    template<typename T> void reset();

private:
    std::variant<
        MouseButton,
        MouseWheel,
        MouseMove,
        KeyboardButton,
        WindowResize
    > m_data;

    template <typename T, typename... Ts>
    [[nodiscard]] static constexpr bool is_in_parameter_pack(const std::variant<Ts...>*)
    {
        return std::disjunction_v<std::is_same<T, Ts>...>;
    }

    template<typename T>
    static constexpr bool is_event_subtype = is_in_parameter_pack<T>(static_cast<decltype(&m_data)>(nullptr));
};

#include "Engine/Events/Event.inl"

#endif // ENGINE_EVENT_HPP