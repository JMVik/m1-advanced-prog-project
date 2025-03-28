#ifndef PROJECT_HEX_HPP
#define PROJECT_HEX_HPP

#include "Math/Math.hpp"
#include <vector>

#include "Ui/GuiText.hpp"

class Hex
{
public:
    Hex(int q, int r, int s);

    [[nodiscard]] int q() const { return m_position.x; }
    [[nodiscard]] int r() const { return m_position.y; }
    [[nodiscard]] int s() const { return m_position.z; }

    void draw(const Vector2f& map_offset, float map_scale);

    bool operator==(const Hex& other) const;

    struct Hash
    {
        size_t operator()(const Hex& hex) const;
    };

private:
    Vector3i m_position;
    std::vector<Vector2f> corners{6};
    GuiText::SP m_text;
};

class Layout
{
public:
    Layout( const Vector2f& size, const Vector2f& origin)
        : m_size(size), m_origin(origin)
    {
    }
    [[nodiscard]] const Vector2f& size() const { return m_size; }
    [[nodiscard]] const Vector2f& origin() const { return m_origin; }

private:
    Vector2f m_size;
    Vector2f m_origin;
};  

const Layout layout_pointy_hex{ Vector2f(50.0f, 50.0f), Vector2f(500.0f, 200.0f) };

#endif // PROJECT_HEX_HPP