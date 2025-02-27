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