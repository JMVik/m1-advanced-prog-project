#include "Graphics/Texture.hpp"

Texture::Texture(SDL_Texture* texture)
    : m_texture(texture)
{
    SDL_QueryTexture(m_texture, nullptr, nullptr, &m_size.x, &m_size.y);
}

Texture::~Texture()
{
    SDL_DestroyTexture(m_texture);
}

void Texture::draw(const Vector2i& position, const Vector2i& size) const
{
    const SDL_Rect dst_rect { position.x, position.y, size.x, size.y };
    SDL_RenderCopy(sdl::g_renderer, m_texture, nullptr, &dst_rect);
}

void Texture::draw(const Vector2i& position) const
{
    const SDL_Rect dst_rect { position.x, position.y, m_size.x, m_size.y };
    SDL_RenderCopy(sdl::g_renderer, m_texture, nullptr, &dst_rect);
}
