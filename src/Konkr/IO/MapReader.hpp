#ifndef KONKR_MAP_READER_HPP
#define KONKR_MAP_READER_HPP

#include <string>

#include "Konkr/Hex/HexContainer.hpp"

namespace map_reader
{
    HexContainer read_map(const std::string& file_path);
} // namespace map_reader

#endif // KONKR_MAP_READER_HPP