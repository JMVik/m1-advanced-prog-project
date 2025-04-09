#ifndef PROJECT_SPRITE_MANAGER_HPP
#define PROJECT_SPRITE_MANAGER_HPP

#include "Graphics/Texture.hpp"

#include <array>
#include <cstdint>

enum class SpriteName : std::uint8_t
{
    Background,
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
    None,
};

class SpriteManager
{
public:
    static Texture::SP get_sprite(SpriteName name);

    using UP = std::unique_ptr<SpriteManager>;

private:
    SpriteManager();

    void load_sprites();

    std::array<Texture::SP, static_cast<int>(SpriteName::None)> m_sprites{};

    static SpriteManager* s_instance;
    friend class Game;
};

#endif // PROJECT_SPRITE_MANAGER_HPP