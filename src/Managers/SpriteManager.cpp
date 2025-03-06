#include "Managers/SpriteManager.hpp"

#include "Utils/Logs.hpp"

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
}

SpriteManager* SpriteManager::s_instance = nullptr;

SpriteManager::SpriteManager()
{
    s_instance = this;
}

void SpriteManager::load_sprites()
{
    SDL_Rect rect = { 0, 0, 32, 48 };
    for (int i = 0; i < 41; i++)
    {
        m_sprites[i] = std::make_shared<Texture>(get_area_texture(rect, sdl::g_texture));
        rect.x += 32;
        if (rect.x >= 256)
        {
            rect.x = 0;
            rect.y += 48;
        }
    }
}

Texture::SP SpriteManager::get_sprite(const int index)
{
    return s_instance->m_sprites[index];
}
