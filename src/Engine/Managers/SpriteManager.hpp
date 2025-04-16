#ifndef ENGINE_SPRITE_MANAGER_HPP
#define ENGINE_SPRITE_MANAGER_HPP

#include "Engine/Graphics/Texture.hpp"

#include <unordered_map>

class SpriteManager
{
public:
    SpriteManager();

    static const Texture::SP& get_sprite(const std::string& name);

    void load_sprites(const Texture::SP& sprite_sheet, const std::unordered_map<std::string, Recti>& sprite_rects);

    using UP = std::unique_ptr<SpriteManager>;

private:
    std::unordered_map<std::string, Texture::SP> m_sprites{};

    static SpriteManager* s_instance;
};

#endif // ENGINE_SPRITE_MANAGER_HPP