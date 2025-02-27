#ifndef PROJECT_SPRITE_MANAGER_HPP
#define PROJECT_SPRITE_MANAGER_HPP

#include "Graphics/Texture.hpp"

#include <array>

class SpriteManager
{
public:
    SpriteManager() = delete;

    static Texture::SP get_sprite(const int index) { return m_sprites[index]; }

private:
    static void load_sprites();

    static std::array<Texture::SP, 41> m_sprites;

    friend class Game;
};

#endif // PROJECT_SPRITE_MANAGER_HPP