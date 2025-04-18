#ifndef ENGINE_ALIGN_HPP
#define ENGINE_ALIGN_HPP

#include <cstdint>

enum class VerticalAlign : std::uint8_t
{
    Float,
    Top,
    Center,
    Bottom
};

enum class HorizontalAlign : std::uint8_t
{
    Float,
    Left,
    Center,
    Right
};

#endif // ENGINE_ALIGN_HPP