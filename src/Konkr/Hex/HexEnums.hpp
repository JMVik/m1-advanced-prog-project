#ifndef KONKR_HEX_ENUMS_HPP
#define KONKR_HEX_ENUMS_HPP

#include <cstdint>

enum class HexType : std::uint8_t
{
    Unknown,
    Territory,
    Decoration,
};

enum class HexDecoration : std::uint8_t
{
    None,
    Villager,
    Soldier,
    Knight,
    Castle,
    Tower
};

enum class HexDirection : std::uint8_t
{
    East,
    NorthEast,
    NorthWest,
    West,
    SouthWest,
    SouthEast
};

#endif // KONKR_HEX_ENUMS_HPP