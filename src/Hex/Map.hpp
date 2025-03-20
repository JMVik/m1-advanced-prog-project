#ifndef PROJECT_MAP_HPP
#define PROJECT_MAP_HPP

#include "Hex/Hex.hpp"

#include <vector>

class Map
{
public:
    explicit Map(int hex_number);

    void update();
    void draw();

private:
    Vector2f m_map_offset{};
    float m_map_scale{ 1.0f };
    std::vector<Hex> m_map;
};

#endif // PROJECT_MAP_HPP