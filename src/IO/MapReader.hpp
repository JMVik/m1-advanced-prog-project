#ifndef PROJECT_MAP_READER_HPP
#define PROJECT_MAP_READER_HPP

#include <string>
#include <set>

#include "Hex/HexTile.hpp"

namespace map_reader
{
    std::set<HexTile, HexTile::Comparator> read_map(const std::string& file_path);
} // namespace map_reader

#endif // PROJECT_MAP_READER_HPP