#include "Konkr/Utils/Constants.hpp"

#include "Engine/Utils/Logs.hpp"

const std::string& sprite_names::from_sprite_type(const SpriteType type)
{
    switch (type)
    {
    case SpriteType::Tile1: 
        return sprite_names::tile1;
    case SpriteType::Tile1_Decoration1: 
        return sprite_names::tile1_decoration1;
    case SpriteType::Tile1_Decoration2: 
        return sprite_names::tile1_decoration2;
    case SpriteType::Tower1: 
        return sprite_names::tower1;
    case SpriteType::CityHall1: 
        return sprite_names::city_hall1;
    case SpriteType::Tile2: 
        return sprite_names::tile2;
    case SpriteType::Tower2: 
        return sprite_names::tower2;
    case SpriteType::CityHall2: 
        return sprite_names::city_hall2;
    case SpriteType::Tile3: 
        return sprite_names::tile3;
    case SpriteType::Villager: 
        return sprite_names::villager;
    case SpriteType::Soldier: 
        return sprite_names::soldier;
    case SpriteType::Knight: 
        return sprite_names::knight;
    default: 
        logs::error("SpriteType not found: {}", static_cast<int>(type));
        return sprite_names::tile1;
    }
}   