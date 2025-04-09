#include "Managers/SpriteManager.hpp"

#include "Utils/Logs.hpp"

#include <cassert>
#include <unordered_map>

namespace
{
    SDL_Texture* get_area_texture(const SDL_Rect rect, SDL_Texture* source)
    {
        SDL_Texture* result = SDL_CreateTexture(sdl::g_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, rect.w, rect.h);
        if (result == nullptr)
        {
            logs::error("SDL_CreateTexture failed: {}", SDL_GetError());
            return nullptr;
        }
        SDL_SetRenderTarget(sdl::g_renderer, result);
        SDL_RenderCopy(sdl::g_renderer, source, &rect, nullptr);
        SDL_SetRenderTarget(sdl::g_renderer, nullptr);
        return result;
    }

    const std::unordered_map<SpriteName, SDL_Rect> sprite_rects
    {
          { SpriteName::Background,        {.x = 880, .y = 0  , .w = 144, .h = 144} },
          { SpriteName::Tile1,             {.x = 4  , .y = 2  , .w = 120, .h = 140} },
          { SpriteName::Tile1_Decoration1, {.x = 132, .y = 2  , .w = 120, .h = 140} },
          { SpriteName::Tile1_Decoration2, {.x = 260, .y = 2  , .w = 120, .h = 140} },
          { SpriteName::Tower1,            {.x = 0  , .y = 720, .w = 64 , .h = 112} },
          { SpriteName::CityHall1,         {.x = 64 , .y = 720, .w = 96 , .h = 96 } },
          { SpriteName::Tile2,             {.x = 4  , .y = 146, .w = 120, .h = 140} },
          { SpriteName::Tower2,            {.x = 160, .y = 720, .w = 64 , .h = 112} },
          { SpriteName::CityHall2,         {.x = 224, .y = 720, .w = 96 , .h = 96 } },
          { SpriteName::Tile3,             {.x = 4  , .y = 290, .w = 120, .h = 140} },
          { SpriteName::Villager,          {.x = 0  , .y = 912, .w = 80 , .h = 80 } },
          { SpriteName::Soldier,           {.x = 96 , .y = 912, .w = 80 , .h = 80 } },
          { SpriteName::Knight,            {.x = 192, .y = 912, .w = 80 , .h = 80 } },
    };
}

SpriteManager* SpriteManager::s_instance = nullptr;

SpriteManager::SpriteManager()
{
    s_instance = this;
}

void SpriteManager::load_sprites()
{
    for (const auto& [name, rect] : sprite_rects)
    {
        SDL_Texture* texture = get_area_texture(rect, sdl::g_texture);
        SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
        if (texture == nullptr)
        {
            logs::error("Failed to create texture for sprite: {}", static_cast<int>(name));
            continue;
        }
        m_sprites[static_cast<int>(name)] = std::make_shared<Texture>(texture);
    }
}

Texture::SP SpriteManager::get_sprite(const SpriteName name)
{
    const int index = static_cast<int>(name);
    assert(index >= 0 && index < static_cast<int>(SpriteName::None) && "index for sprite must be between 0 and count.");
    return s_instance->m_sprites[index];
}
