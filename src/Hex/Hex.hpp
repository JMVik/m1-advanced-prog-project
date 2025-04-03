#ifndef PROJECT_HEX_HPP
#define PROJECT_HEX_HPP

#include "Math/Math.hpp"

class Hex
{
public:
    Hex(int q, int r, int s);

    [[nodiscard]] int q() const { return m_position.x; }
    [[nodiscard]] int r() const { return m_position.y; }
    [[nodiscard]] int s() const { return m_position.z; }

    bool operator==(const Hex& other) const;

private:
    Vector3i m_position;
};

#endif // PROJECT_HEX_HPP