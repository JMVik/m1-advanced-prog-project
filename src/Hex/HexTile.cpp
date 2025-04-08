#include "Hex/HexTile.hpp"

#include <cassert>
#include <format>

#include "Utils/Sdl.hpp"

HexTile::HexTile(const int q, const int r, const int s, const HexType type, const HexDecoration decoration, const int player)
    : m_position(q, r, s), m_type(type), m_decoration(decoration), m_player(player)
{
    assert(q + r + s == 0 && "Coordinates q+r+s must be equal to 0.");

    switch (type)
    {
    case HexType::Decoration:
        m_sprite_tile = SpriteName::Tile1_Decoration2;
        break;
    case HexType::Territory:
        if (player == 1)
            m_sprite_tile = SpriteName::Tile1;
        else if (player == 2)
            m_sprite_tile = SpriteName::Tile2;
        else 
            m_sprite_tile = SpriteName::Tile3;
        break;
    }

    switch (decoration)
    {
    case HexDecoration::Tower:
        if (player == 1)
            m_sprite_decoration = SpriteName::Tower1;
        else if (player == 2)
            m_sprite_decoration = SpriteName::Tower2;
        break;
    case HexDecoration::Castle:
        if (player == 1)
            m_sprite_decoration = SpriteName::CityHall1;
        else if (player == 2)
            m_sprite_decoration = SpriteName::CityHall2;
        break;
    case HexDecoration::Villager:
        m_sprite_decoration = SpriteName::Villager;
        break;
    }
}

bool HexTile::operator==(const HexTile& other) const
{
    return m_position == other.m_position;
}