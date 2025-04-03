#include "Hex/HexTile.hpp"

#include <cassert>
#include <format>

#include "Utils/Sdl.hpp"

namespace
{
    std::string hex_type_to_string(const HexType type)
    {
        switch (type)
        {
        case HexType::Unknown: return "?";
        case HexType::Territory: return "T";
        case HexType::Decoration: return "D";
        default: return "Invalid";
        }
    }

    std::string hex_state_to_string(const HexState state)
    {
        switch (state)
        {
        case HexState::None: return "X";
        case HexState::Villager: return "V";
        case HexState::Castle: return "C";
        case HexState::Tower: return "T";
        default: return "Invalid";
        }
    }
}

HexTile::HexTile(const int q, const int r, const int s, const HexType type, const HexState state, const int player)
    : m_position(q, r, s), m_type(type), m_state(state), m_player(player)
{
    assert(q + r + s == 0 && "Coordinates q+r+s must be equal to 0.");
    m_text = std::make_shared<GuiText>(std::format("{} {} {}", hex_type_to_string(type), player, hex_state_to_string(state)));
}

bool HexTile::operator==(const HexTile& other) const
{
    return m_position == other.m_position;
}