#include "Hex/Hex.hpp"

#include <cassert>

#include "Utils/Sdl.hpp"

Hex::Hex(const int q, const int r, const int s)
    : m_position(q, r, s)
{
    assert(q + r + s == 0 && "Coordinates q+r+s must be equal to 0.");
}

bool Hex::operator==(const Hex& other) const
{
    return m_position == other.m_position;
}