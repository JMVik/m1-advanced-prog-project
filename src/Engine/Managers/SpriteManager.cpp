#include "Engine/Managers/SpriteManager.hpp"

#include "Engine/Utils/Logs.hpp"

SpriteManager* SpriteManager::s_instance = nullptr;

SpriteManager::SpriteManager()
{
    s_instance = this;
}

void SpriteManager::load_sprites(const Texture::SP& sprite_sheet, const std::unordered_map<std::string, Recti>& sprite_rects)
{
    for (const auto& [name, rect] : sprite_rects)
    {
        SDL_Rect sdl_rect = { rect.x, rect.y, rect.w, rect.h };
        SDL_Texture* texture = sdl::extract_texture_from_texture(sprite_sheet->get_texture(), sdl_rect);
        SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
        if (texture == nullptr)
        {
            logs::error("Failed to create texture for sprite: {}", name);
            continue;
        }
        m_sprites[name] = std::make_shared<Texture>(texture);
    }
}

Texture::SP SpriteManager::get_sprite(const std::string& name)
{
    if (!s_instance->m_sprites.contains(name))
    {
        logs::error("Sprite not found in sprites : {}", name);
        return nullptr;
    }
    return s_instance->m_sprites[name];
}

Texture::SP SpriteManager::get_sprite(const std::string* name)
{
    if (name == nullptr || !s_instance->m_sprites.contains(*name))
    {
        logs::error("Sprite name is null or not found in sprites {}", name);
        return nullptr;
    }
    return s_instance->m_sprites[*name];
}
