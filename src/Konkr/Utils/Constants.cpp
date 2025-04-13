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
    default: 
        logs::error("SpriteType not found: {}", static_cast<int>(type));
        return tile1;
    }
}   