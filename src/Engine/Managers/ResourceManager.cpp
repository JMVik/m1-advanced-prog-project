#include "Engine/Managers/ResourceManager.hpp"

#include "Engine/Utils/Logs.hpp"

ResourceManager* ResourceManager::s_instance = nullptr;

ResourceManager::ResourceManager()
{
    if (s_instance != nullptr)
    {
        logs::error("Only one ResourceManager can exist.");
        throw std::runtime_error("ResourceManager already exists");
    }
    s_instance = this;
}

void ResourceManager::load_sprites(const Texture::SP& sprite_sheet, const std::unordered_map<std::string, Recti>& sprite_rects)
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

void ResourceManager::load_font(const std::string& name, const std::string& path)
{
    m_fonts[name] = std::make_shared<Font>(path);
}

const Texture::SP& ResourceManager::get_sprite(const std::string& name)
{
    if (!s_instance->m_sprites.contains(name))
    {
        logs::error("Sprite not found in sprites : {}", name);
        throw std::runtime_error("Sprite not found");
    }
    return s_instance->m_sprites[name];
}

const Font::SP& ResourceManager::get_font(const std::string& name)
{
    if (!s_instance->m_fonts.contains(name))
    {
        logs::error("Font not found in fonts : {}", name);
        throw std::runtime_error("Font not found");
    }
    return s_instance->m_fonts[name];
}
