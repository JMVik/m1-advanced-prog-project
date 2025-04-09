#ifndef PROJECT_MAP_READER_HPP
#define PROJECT_MAP_READER_HPP

#include <string>

#include "Hex/HexContainer.hpp"

namespace map_reader
{
    HexContainer read_map(const std::string& file_path);
} // namespace map_reader

#endif // PROJECT_MAP_READER_HPP