#ifndef KONKR_HEX_CONTAINER_HPP
#define KONKR_HEX_CONTAINER_HPP

#include "Konkr/Hex/HexTile.hpp"

#include <vector>

class HexContainer
{
public:
    HexContainer() = default;

    void add_hex(const HexTile& hex);

    std::vector<HexTile>::iterator begin() { return m_hexes.begin(); }
    std::vector<HexTile>::iterator end() { return m_hexes.end(); }
    [[nodiscard]] std::vector<HexTile>::const_iterator begin() const { return m_hexes.begin(); }
    [[nodiscard]] std::vector<HexTile>::const_iterator end() const { return m_hexes.end(); }
    [[nodiscard]] std::vector<HexTile>::const_iterator cbegin() const { return m_hexes.cbegin(); }
    [[nodiscard]] std::vector<HexTile>::const_iterator cend() const { return m_hexes.cend(); }
    HexTile& operator[](const size_t index) { return m_hexes[index]; }
    const HexTile& operator[](const size_t index) const { return m_hexes[index]; }
    [[nodiscard]] size_t size() const { return m_hexes.size(); }
    [[nodiscard]] bool empty() const { return m_hexes.empty(); }

private:
    std::vector<HexTile> m_hexes;
};

#endif // KONKR_HEX_CONTAINER_HPP