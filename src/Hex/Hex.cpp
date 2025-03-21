#include "Hex/Hex.hpp"

#include <cassert>
#include <cmath>
#include <numbers>

#include "Utils/Sdl.hpp"

Hex::Hex(const int q, const int r, const int s)
    : m_position(q, r, s)
{
    assert(q + r + s == 0 && "Coordinates q+r+s must be equal to 0.");
    m_text = std::make_shared<GuiText>(std::to_string(q) + "," + std::to_string(r) + "," + std::to_string(s));
}

void Hex::draw(const Vector2f& map_offset, const float map_scale)
{
    const Vector2f& size = layout_pointy_hex.size();
    const Vector2f pixel = (Vector2f{
    size.x * (std::numbers::sqrt3_v<float> * static_cast<float>(q()) + std::numbers::sqrt3_v<float> / 2.0f * static_cast<float>(r())),
    size.y * (3.0f / 2.0f * static_cast<float>(r()))
    } + layout_pointy_hex.origin()) * map_scale + map_offset;

    SDL_SetRenderDrawColor(sdl::g_renderer, 255, 255, 0, 0);
    SDL_RenderDrawPoint(sdl::g_renderer, static_cast<int>(pixel.x), static_cast<int>(pixel.y));

    for (int i = 0; i < 6; i++)
    {
        const float angle = 2.0f * std::numbers::pi_v<float> * (static_cast<float>(i) + 0.5f) / 6.0f;
        corners[i] = {
            pixel.x + size.x * map_scale * std::cos(angle),
            pixel.y + size.y * map_scale * std::sin(angle)
        };
    }

    for (int i = 0; i < 6; i++)
    {
        const int j = (i + 1) % 6;
        SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 0);
        SDL_RenderDrawLine(sdl::g_renderer, static_cast<int>(corners[i].x), static_cast<int>(corners[i].y), static_cast<int>(corners[j].x), static_cast<int>(corners[j].y));
    }

    const Vector2i& text_size = m_text->get_size();
    m_text->set_position(Vector2i{ static_cast<int>(pixel.x) - text_size.x / 2, static_cast<int>(pixel.y) - text_size.y / 2 });
    m_text->draw();
}

size_t Hex::Hash::operator()(const Hex& hex) const
{
    return std::hash<int>{}(hex.q()) ^ std::hash<int>{}(hex.r()) ^ std::hash<int>{}(hex.s());
}

bool Hex::operator==(const Hex& other) const
{
    return m_position == other.m_position;
}