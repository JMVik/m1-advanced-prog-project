#ifndef PROJECT_SPRITE_MANAGER_HPP
#define PROJECT_SPRITE_MANAGER_HPP

#include "Graphics/Texture.hpp"

#include <array>

class SpriteManager
{
public:
    static Texture::SP get_sprite(int index);

    using UP = std::unique_ptr<SpriteManager>;

private:
    SpriteManager();

    void load_sprites();

    std::array<Texture::SP, 41> m_sprites{};

    static SpriteManager* s_instance;
    friend class Game;
};

#endif // PROJECT_SPRITE_MANAGER_HPP