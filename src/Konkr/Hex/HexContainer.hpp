#ifndef KONKR_HEX_CONTAINER_HPP
#define KONKR_HEX_CONTAINER_HPP

#include "Konkr/Hex/HexTile.hpp"

#include <map>

class HexContainer
{
private:
    struct Comparator2
    {
        bool operator()(const Vector3i& a, const Vector3i& b) const
        {
            if (a.y != b.y)
                return a.y < b.y;
            return a.x < b.x;
        }
    };

    std::map<Vector3i, HexTile, Comparator2> m_hex_map;

public:
    HexContainer() = default;

    void add_hex(const HexTile& hex);
    [[nodiscard]] bool contains(int q, int r, int s) const;

    auto at(const int q, const int r, const int s) -> decltype(m_hex_map.at(Vector3i{ q, r, s })) { return m_hex_map.at(Vector3i{ q, r, s }); }
    auto begin() -> decltype(m_hex_map.begin()) { return m_hex_map.begin(); }
    auto end() -> decltype(m_hex_map.end()) { return m_hex_map.end(); }
};

#endif // KONKR_HEX_CONTAINER_HPP