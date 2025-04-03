#include "IO/MapReader.hpp"

#include <fstream>
#include <sstream>

#include "Utils/Logs.hpp"

namespace
{
    std::vector<std::string> split(std::string str, const std::string& delimiter)
    {
        std::vector<std::string> tokens;
        size_t pos;
        while ((pos = str.find(delimiter)) != std::string::npos)
        {
            std::string token = str.substr(0, pos);
            tokens.push_back(token);
            str.erase(0, pos + delimiter.length());
        }
        tokens.push_back(str);
        return tokens;
    }

    HexType string_to_hex_type(const std::string& type_str)
    {
        if (type_str == "D")
            return HexType::Decoration;
        if (type_str == "T")
            return HexType::Territory;
        logs::error("Unknown hextype {} in map", type_str);
        return HexType::Unknown;
    }

    HexState string_to_hex_state(const std::string& state_str)
    {
        if (state_str == "V")
            return HexState::Villager;
        if (state_str == "C")
            return HexState::Castle;
        if (state_str == "T")
            return HexState::Tower;
        return HexState::None;
    }
}

std::vector<HexTile> map_reader::read_map(const std::string& file_path)
{
    std::vector<HexTile> map;

    std::ifstream file{ file_path };
    if (!file.is_open())
    {
        logs::error("Failed to open map file: {}", file_path);
        return map;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::vector<std::string> tokens = split(line, ";");
        if (tokens.size() != 6)
        {
            logs::error("Invalid map line: {}", line);
            return {};
        }
        int q = std::stoi(tokens[0]);
        int r = std::stoi(tokens[1]);
        int s = std::stoi(tokens[2]);
        int player = std::stoi(tokens[3]);
        HexType type = string_to_hex_type(tokens[4]);
        HexState state = string_to_hex_state(tokens[5]);
        if (q + r + s != 0)
        {
            logs::error("Invalid hex coordinates: {}, {}, {}", q, r, s);
            return {};
        }
        map.emplace_back(q, r, s, type, state, player);
    }
    return map;
}
