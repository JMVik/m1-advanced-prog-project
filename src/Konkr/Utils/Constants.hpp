#ifndef KONKR_CONSTANTS_HPP
#define KONKR_CONSTANTS_HPP

#include <string>
#include <unordered_map>
#include <cstdint>

#include "Engine/Graphics/Color.hpp"
#include "Engine/Math/Math.hpp"
#include "Konkr/Hex/HexEnums.hpp"

#define macro_str(s) #s
#define macro_xstr(s) macro_str(s)
#define RES_PATH std::string(macro_xstr(DEF_RES_PATH))

enum class SpriteType : std::uint8_t
{
    Tile1,
    Tile1_Decoration1,
    Tile1_Decoration2,
    Tower1,
    CityHall1,
    Tile2,
    Tower2,
    CityHall2,
    Tile3,
    Villager,
    Soldier,
    Knight,
    Highlighted,
    None
};

namespace sprite_names
{
    inline const std::string tile1 = "Tile1";
    inline const std::string tile1_decoration1 = "Tile1_Decoration1";
    inline const std::string tile1_decoration2 = "Tile1_Decoration2";
    inline const std::string tower1 = "Tower1";
    inline const std::string city_hall1 = "CityHall1";
    inline const std::string tile2 = "Tile2";
    inline const std::string tower2 = "Tower2";
    inline const std::string city_hall2 = "CityHall2";
    inline const std::string tile3 = "Tile3";
    inline const std::string villager = "Villager";
    inline const std::string soldier = "Soldier";
    inline const std::string knight = "Knight";
    inline const std::string hightlighted = "Highlighted";
    inline const std::string fence_NW = "Fence_NW";
    inline const std::string fence_NE = "Fence_NE";
    inline const std::string fence_SE = "Fence_SE";
    inline const std::string fence_SW = "Fence_SW";
    inline const std::string fence_W = "Fence_W";
    inline const std::string fence_E = "Fence_E";

    const std::string& from_sprite_type(SpriteType type);
    const std::string& from_hex_direction(HexDirection direction);
} // namespace sprite_names

namespace constants
{
    inline const std::string path_font = RES_PATH + "/fonts/PixelifySans-regular.ttf";
    inline const std::string path_sprite_sheet = RES_PATH + "/imgs/GameSpriteSheet.png";
    inline const std::string path_hex_map1 = RES_PATH + "/maps/map01.map";

    inline constexpr Color background_color { 99, 197, 207, 255 };
    inline constexpr float initial_hex_size = 50.0f;
    inline constexpr float max_hex_size = 150.0f;
    inline constexpr float min_hex_size = 10.0f;
    inline constexpr float hex_size_step = 5.0f;
    inline constexpr float hex_map_move_velocity = 300.0f;

    inline const std::unordered_map<SpriteType, float> sprite_decoration_factor =
    {
        { SpriteType::Tower1, 1.5f },
        { SpriteType::CityHall1, 1.5f },
        { SpriteType::Tower2, 1.5f },
        { SpriteType::CityHall2, 1.5f },
        { SpriteType::Villager, 1.0f },
        { SpriteType::Soldier, 1.0f },
        { SpriteType::Knight, 1.0f }
    };

    inline const std::unordered_map<std::string, Recti> sprite_rects
    {
          { sprite_names::tile1,             Recti {4  , 2  , 120, 140} },
          { sprite_names::tile1_decoration1, Recti {132, 2  , 120, 140} },
          { sprite_names::tile1_decoration2, Recti {260, 2  , 120, 140} },
          { sprite_names::tower1,            Recti {0  , 720, 48 , 84 } },
          { sprite_names::city_hall1,        Recti {96 , 720, 75 , 75 } },
          { sprite_names::tile2,             Recti {4  , 146, 120, 140} },
          { sprite_names::tower2,            Recti {48 , 720, 48 , 84 } },
          { sprite_names::city_hall2,        Recti {176, 720, 75 , 75 } },
          { sprite_names::tile3,             Recti {4  , 290, 120, 140} },
          { sprite_names::villager,          Recti {0  , 912, 72 , 80 } },
          { sprite_names::soldier,           Recti {80 , 912, 72 , 80 } },
          { sprite_names::knight,            Recti {169, 912, 80 , 80 } },
          { sprite_names::hightlighted,      Recti {644, 354, 120, 140} },
          { sprite_names::fence_NW,          Recti {388, 2  , 120, 140} },
          { sprite_names::fence_NE,          Recti {516, 2  , 120, 140} },
          { sprite_names::fence_W,           Recti {644, 2  , 120, 140} },
          { sprite_names::fence_SE,          Recti {388, 146, 120, 140} },
          { sprite_names::fence_SW,          Recti {516, 146, 120, 140} },
          { sprite_names::fence_E,           Recti {644, 146, 120, 140} },
    };
} // namespace constants

#endif // KONKR_CONSTANTS_HPP