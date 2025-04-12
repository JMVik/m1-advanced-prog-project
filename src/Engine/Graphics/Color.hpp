#ifndef ENGINE_COLOR_HPP
#define ENGINE_COLOR_HPP

#include <cstdint>

class Color
{
public:
    constexpr Color() = default;
    constexpr Color(const uint8_t r, const uint8_t g, const uint8_t b, const uint8_t a = 255) : r(r), g(g), b(b), a(a) {}
    
    uint8_t r{ 0 };
    uint8_t g{ 0 };
    uint8_t b{ 0 };
    uint8_t a{ 255 };
};

#endif // ENGINE_COLOR_HPP