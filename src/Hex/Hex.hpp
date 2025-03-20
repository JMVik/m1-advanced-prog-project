#ifndef PROJECT_HEX_HPP
#define PROJECT_HEX_HPP

#include "Math/Math.hpp"
#include <numbers>
#include <vector>

class Hex
{
public:
    Hex(int q, int r, int s);

    [[nodiscard]] int q() const { return m_position.x; }
    [[nodiscard]] int r() const { return m_position.y; }
    [[nodiscard]] int s() const { return m_position.z; }

    void draw(const Vector2f& map_offset, float map_scale);

    struct Hash
    {
        size_t operator()(const Hex& hex) const;
    };

    bool operator==(const Hex& other) const;

private:
    Vector3i m_position;
    std::vector<Vector2f> corners{6};
};

class Orientation
{
public:
    Orientation(const Mat2f& forward, const Mat2f& inverse, const float angle)
        : m_forward(forward), m_inverse(inverse), m_angle(angle)
    {
    }

    [[nodiscard]] const Mat2f& forward() const { return m_forward; }
    [[nodiscard]] const Mat2f& inverse() const { return m_inverse; }
    [[nodiscard]] float angle() const { return m_angle; }

private:
    Mat2f m_forward;
    Mat2f m_inverse;
    float m_angle;
};

const Orientation layout_pointy {
    Mat2f{ static_cast<float>(std::numbers::sqrt3), static_cast<float>(std::numbers::sqrt3) / 2.0f, 0.0f, 3.0f / 2.0f },
    Mat2f{ static_cast<float>(std::numbers::sqrt3) / 3.0f, -1.0f / 3.0f, 0.0f, 2.0f / 3.0f },
    0.5f
};

class Layout
{
public:
    Layout(const Orientation& orientation, const Vector2f& size, const Vector2f& origin)
        : m_orientation(orientation), m_size(size), m_origin(origin)
    {
    }
    [[nodiscard]] const Orientation& orientation() const { return m_orientation; }
    [[nodiscard]] const Vector2f& size() const { return m_size; }
    [[nodiscard]] const Vector2f& origin() const { return m_origin; }

private:
    Orientation m_orientation;
    Vector2f m_size;
    Vector2f m_origin;
};  

const Layout layout_pointy_hex{ layout_pointy, Vector2f(50.0f, 50.0f), Vector2f(500.0f, 200.0f) };

#endif // PROJECT_HEX_HPP