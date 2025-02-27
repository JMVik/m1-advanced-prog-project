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
    m_texture = SDL_CreateTextureFromSurface(sdl::g_renderer, surface);
    SDL_FreeSurface(surface);
    if (m_texture == nullptr)
    {
        logs::error("SDL_CreateTextureFromSurface failed: {}", SDL_GetError());
        return;
    }
    SDL_QueryTexture(m_texture, nullptr, nullptr, &m_size.x, &m_size.y);
}

GuiText::~GuiText()
{
    SDL_DestroyTexture(m_texture);
}

void GuiText::draw()
{
    const SDL_Rect rect{ m_position.x, m_position.y, m_size.x, m_size.y };
    SDL_RenderCopy(sdl::g_renderer, m_texture, nullptr, &rect);
}
