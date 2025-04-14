#include "Konkr/Hex/HexContainer.hpp"

void HexContainer::add_hex(const HexTile& hex)
{
    m_hex_map.emplace(hex.get_position(), hex);
}

bool HexContainer::contains(const int q, const int r, const int s) const
{
    return m_hex_map.contains(Vector3i{ q, r,s });
}
