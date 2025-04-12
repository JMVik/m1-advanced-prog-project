#ifndef ENGINE_SPRITE_MANAGER_HPP
#define ENGINE_SPRITE_MANAGER_HPP

#include "Engine/Graphics/Texture.hpp"

#include <unordered_map>

class SpriteManager
{
public:
    static Texture::SP get_sprite(const std::string& name);
    static Texture::SP get_sprite(const std::string* name);

    using UP = std::unique_ptr<SpriteManager>;

private:
    SpriteManager();

    void load_sprites(const Texture::SP& sprite_sheet, const std::unordered_map<std::string, Recti>& sprite_rects);

    std::unordered_map<std::string, Texture::SP> m_sprites{};

    static SpriteManager* s_instance;
    friend class Konkr;
};

#endif // ENGINE_SPRITE_MANAGER_HPP