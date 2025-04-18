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
    Tile0,

    Tile1,
    Tile1_Decoration1,
    Tile1_Decoration2,
    Tower1,
    CityHall1,

    Tile2,
    Tower2,
    CityHall2,

    Tile3,
    Tower3,
    CityHall3,

    Tile4,
    Tower4,
    CityHall4,

    Villager,
    Soldier,
    Knight,

    Highlighted,
    None,
};

namespace sprite_names
{
    inline const std::string tile0 = "Tile0";
    inline const std::string tile1 = "Tile1";
    inline const std::string tile1_decoration1 = "Tile1_Decoration1";
    inline const std::string tile1_decoration2 = "Tile1_Decoration2";
    inline const std::string tower1 = "Tower1";
    inline const std::string city_hall1 = "CityHall1";
    inline const std::string tile2 = "Tile2";
    inline const std::string tower2 = "Tower2";
    inline const std::string city_hall2 = "CityHall2";
    inline const std::string tile3 = "Tile3";
    inline const std::string tower3 = "Tower3";
    inline const std::string city_hall3 = "CityHall3";
    inline const std::string tile4 = "Tile4";
    inline const std::string tower4 = "Tower4";
    inline const std::string city_hall4 = "CityHall4";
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

    inline const std::string ui_rect_depth_red = "UI_Rect_Depth_Red";
    inline const std::string ui_rect_red = "UI_Rect_Red";
    inline const std::string ui_rect_depth_blue = "UI_Rect_Depth_Blue";
    inline const std::string ui_rect_blue = "UI_Rect_Blue";
    inline const std::string ui_rect_depth_white = "UI_Rect_Depth_White";
    inline const std::string ui_rect_white = "UI_Rect_White";
    inline const std::string ui_square_grey = "UI_Square_Grey";
    inline const std::string ui_16_9_grey = "UI_16_9_Grey";

    const std::string& from_sprite_type(SpriteType type);
    const std::string& from_hex_direction(HexDirection direction);
} // namespace sprite_names

namespace constants
{
    inline const std::string main_font = "Kenney-Future";
    inline const std::string path_font = RES_PATH + "/fonts/Kenney-Future.ttf";
    inline const std::string path_game_sprite_sheet = RES_PATH + "/imgs/GameSpriteSheet.png";
    inline const std::string path_ui_sprite_sheet = RES_PATH + "/imgs/UiSpriteSheet.png";
    inline const std::string path_hex_map1 = RES_PATH + "/maps/map01.map";
    inline const std::string path_hex_map4 = RES_PATH + "/maps/map04.map";

    inline constexpr Color background_color { 99, 197, 207, 255 };
    inline constexpr float initial_hex_size = 50.0f;
    inline constexpr float max_hex_size = 150.0f;
    inline constexpr float min_hex_size = 10.0f;
    inline constexpr float hex_size_step = 5.0f;
    inline constexpr float hex_map_move_velocity = 300.0f;
    inline constexpr float building_sprite_factor = 1.5f;
    inline constexpr float unit_sprite_factor = 1.0f;

    float get_sprite_decoration_factor(SpriteType sprite);

    inline const std::unordered_map<std::string, Recti> game_sprite_rects
    {
          { sprite_names::tile0,             Recti {4  , 290, 120, 140} },

          { sprite_names::tile1,             Recti {4  , 2  , 120, 140} },
          { sprite_names::tile1_decoration1, Recti {132, 2  , 120, 140} },
          { sprite_names::tile1_decoration2, Recti {260, 2  , 120, 140} },
          { sprite_names::tower1,            Recti {0  , 720, 48 , 84 } },
          { sprite_names::city_hall1,        Recti {0  , 816, 75 , 75 } },

          { sprite_names::tile2,             Recti {4  , 146, 120, 140} },
          { sprite_names::tower2,            Recti {48 , 720, 48 , 84 } },
          { sprite_names::city_hall2,        Recti {80 , 816, 75 , 75 } },

          { sprite_names::tile3,             Recti {132, 146, 120, 140} },
          { sprite_names::tower3,            Recti {96 , 720, 48 , 84 } },
          { sprite_names::city_hall3,        Recti {160, 816, 75 , 75 } },

          { sprite_names::tile4,             Recti {260, 146, 120, 140} },
          { sprite_names::tower4,            Recti {144, 720, 48 , 84 } },
          { sprite_names::city_hall4,        Recti {240, 816, 75 , 75 } },

          { sprite_names::villager,          Recti {0  , 912, 64 , 80 } },
          { sprite_names::soldier,           Recti {80 , 912, 64 , 80 } },
          { sprite_names::knight,            Recti {160, 912, 80 , 80 } },

          { sprite_names::hightlighted,      Recti {644, 354, 120, 140} },

          { sprite_names::fence_NW,          Recti {388, 2  , 120, 140} },
          { sprite_names::fence_NE,          Recti {516, 2  , 120, 140} },
          { sprite_names::fence_W,           Recti {644, 2  , 120, 140} },
          { sprite_names::fence_SE,          Recti {388, 146, 120, 140} },
          { sprite_names::fence_SW,          Recti {516, 146, 120, 140} },
          { sprite_names::fence_E,           Recti {644, 146, 120, 140} },
    };

    const std::unordered_map<std::string, Recti> ui_sprite_rects = 
    {
        { sprite_names::ui_rect_depth_red,   Recti {0  , 0  , 192, 64 } },
        { sprite_names::ui_rect_red,         Recti {192, 0  , 192, 64 } },
        { sprite_names::ui_rect_depth_blue,  Recti {0  , 64 , 192, 64 } },
        { sprite_names::ui_rect_blue,        Recti {192, 64 , 192, 64 } },
        { sprite_names::ui_rect_depth_white, Recti {0  , 128, 192, 64 } },
        { sprite_names::ui_rect_white,       Recti {192, 128, 192, 64 } },
        { sprite_names::ui_square_grey,      Recti {384, 0  , 128, 128} },
        { sprite_names::ui_16_9_grey,        Recti {512, 0  , 256, 144} },
    };
} // namespace constants

#endif // KONKR_CONSTANTS_HPP