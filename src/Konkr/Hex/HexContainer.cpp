#include "Konkr/Hex/HexContainer.hpp"

#include <algorithm>

void HexContainer::add_hex(const HexTile& hex)
{
    m_hexes.push_back(hex);
    std::ranges::sort(m_hexes, HexTile::Comparator());
}
