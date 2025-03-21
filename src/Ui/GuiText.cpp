#include "Ui/GuiText.hpp"

#include "Utils/Logs.hpp"

GuiText::GuiText(std::string text)
    : m_text(std::move(text))
{
    SDL_Surface* surface = TTF_RenderText_Solid(sdl::g_font, m_text.c_str(), {255, 255, 255, 255});
    if (surface == nullptr)
    {
        logs::error("TTF_RenderText_Solid failed: {}", TTF_GetError());
        return;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(sdl::g_renderer, surface);
    SDL_FreeSurface(surface);
    if (texture == nullptr)
    {
        logs::error("SDL_CreateTextureFromSurface failed: {}", SDL_GetError());
        return;
    }
    m_texture = std::make_shared<Texture>(texture);
    m_size = m_texture->get_size();
}

void GuiText::draw()
{
    m_texture->draw(m_position);
}
