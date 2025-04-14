#ifndef KONKR_HEX_UTILS_HPP
#define KONKR_HEX_UTILS_HPP

#include "Konkr/Hex/HexContainer.hpp"

namespace hex_utils
{
    std::vector<HexTile::REF> get_possible_hex_moves(HexContainer& hexes, const HexTile& from, int player);
    bool path_exist_between(HexContainer& hexes, const HexTile& from, const HexTile& to, int player);
    int distance(const HexTile& from, const HexTile& to);
    std::vector<HexTile> get_neighbors(HexContainer& hexes, const HexTile& hex, int player);
    bool neighbor_good(const HexTile& hex, int player);
} // namespace hex_utils

#endif // KONKR_HEX_UTILS_HPP