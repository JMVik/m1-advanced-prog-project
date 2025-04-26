#include "Konkr/Hex/HexContainer.hpp"

#include <ranges>

HexTile::REF HexContainer::add_hex(const HexTile& hex)
{
    m_hex_map.emplace(hex.get_position(), hex);
    return std::ref(m_hex_map.at(hex.get_position()));
}

void HexContainer::remove_hex(const Vector3i& pos)
{
    m_hex_map.erase(pos);
}

std::optional<HexTile::REF> HexContainer::get_neighbor(const HexTile& from, HexDirection direction)
{
    const Vector3i neighbor_pos = from.get_position() + neighbor_directions[static_cast<std::size_t>(direction)];
    if (m_hex_map.contains(neighbor_pos))
        return std::ref(m_hex_map.at(neighbor_pos));
    return std::nullopt;
}

std::vector<HexTile::REF> HexContainer::get_player_hexes(const int player)
{
    std::vector<HexTile::REF> result;
    for (HexTile& hex : m_hex_map | std::views::values)
        if (hex.get_player() == player)
            result.push_back(std::ref(hex));
    return result;
}

std::vector<HexTile::REF> HexContainer::get_neighbors(const HexTile& from)
{
    return get_neighbors_if(from, [](const HexTile&) { return true; });
}

void HexContainer::clear()
{
    m_hex_map.clear();
}
