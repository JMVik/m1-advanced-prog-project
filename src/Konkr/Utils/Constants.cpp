#include "Konkr/Utils/Constants.hpp"

#include "Engine/Utils/Logs.hpp"

const std::string& sprite_names::from_sprite_type(const SpriteType type)
{
    switch (type)
    {
    case SpriteType::Tile1: 
        return tile1;
    case SpriteType::Tile1_Decoration1: 
        return tile1_decoration1;
    case SpriteType::Tile1_Decoration2: 
        return tile1_decoration2;
    case SpriteType::Tower1: 
        return tower1;
    case SpriteType::CityHall1: 
        return city_hall1;
    case SpriteType::Tile2: 
        return tile2;
    case SpriteType::Tower2: 
        return tower2;
    case SpriteType::CityHall2: 
        return city_hall2;
    case SpriteType::Tile3: 
        return tile3;
    case SpriteType::Villager: 
        return villager;
    case SpriteType::Soldier: 
        return soldier;
    case SpriteType::Knight: 
        return knight;
    case SpriteType::Highlighted:
        return hightlighted;
    default: 
        logs::error("SpriteType not found: {}", static_cast<int>(type));
        return tile1;
    }
}

const std::string& sprite_names::from_hex_direction(HexDirection direction)
{
    switch (direction)
    {
    case HexDirection::NorthWest:
        return fence_NW;
    case HexDirection::NorthEast:
        return fence_NE;
    case HexDirection::SouthEast:
        return fence_SE;
    case HexDirection::SouthWest:
        return fence_SW;
    case HexDirection::West:
        return fence_W;
    case HexDirection::East:
        return fence_E;
    default:
        logs::error("HexDirection not found: {}", static_cast<int>(direction));
        return fence_NW;
    }
}   