#ifndef ENGINE_GUI_ENUMS_HPP
#define ENGINE_GUI_ENUMS_HPP

#include <cstdint>

enum class VerticalAnchor : std::uint8_t
{
    Float,
    Top,
    Center,
    Bottom
};

enum class HorizontalAnchor : std::uint8_t
{
    Float,
    Left,
    Center,
    Right
};

enum class AlignItems : std::uint8_t
{
    None,
    Row,
    Column
};

#endif // ENGINE_GUI_ENUMS_HPP