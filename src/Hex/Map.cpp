#include "Hex/Map.hpp"

#include <numbers>

#include "Inputs/Keyboard.hpp"
#include "Managers/TimeManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Sdl.hpp"

Map::Map(std::vector<HexTile> map)
    : m_map(std::move(map))
{
}

void Map::update()
{
    const float delta_time = TimeManager::get_delta_time();
    if (Keyboard::is_key_pressed(Keyboard::Key::Left))
        m_map_offset.x -= 200 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Right))
        m_map_offset.x += 200 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Up))
        m_map_offset.y -= 200 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Down))
        m_map_offset.y += 200 * delta_time;
}

void Map::draw()
{
    for (const HexTile& hex : m_map)
        draw_hex(hex);
}

void Map::on_mouse_wheel(const Event::MouseWheel& event)
{
    if (event.vertical_delta > 0)
        m_map_scale = std::min(2.0f, m_map_scale + 0.1f);
    else
        m_map_scale = std::max(0.5f, m_map_scale - 0.1f);
}

void Map::on_mouse_move(const Event::MouseMove& event)
{
    m_hovered_hex = pixel_to_hex(event.x, event.y);

    //if (m_hovered_hex.has_value())
    //{
    //    logs::message("Hexagone survolé: {},{},{}",
    //        m_map[m_hovered_hex.value()].q(),
    //        m_map[m_hovered_hex.value()].r(),
    //        m_map[m_hovered_hex.value()].s());
    //}
}

void Map::on_mouse_button_down(const Event::MouseButton& event) {
    if (event.button == Mouse::Button::Left && event.state == Event::State::Pressed)
    {
        try {
            m_selected_hex = pixel_to_hex(event.x, event.y);

            if (m_selected_hex.has_value())
            {
                logs::message("Hexagone sélectionné: {},{},{}",
                    m_map[m_selected_hex.value()].q(),
                    m_map[m_selected_hex.value()].r(),
                    m_map[m_selected_hex.value()].s());
            }
            else
            {
                m_selected_hex = std::nullopt;
                logs::message("Aucun hexagone sélectionné");
            }
        }
        catch (const std::exception& e) {
            logs::error("Exception lors de la sélection d'un hexagone: {}", e.what());
            m_selected_hex = std::nullopt;
        }
    }
}

void Map::on_key_pressed(const Event::KeyboardButton& event)
{
    if (event.key == Keyboard::Key::R)
    {
        m_map_offset = { 0.0f, 0.0f };
        m_map_scale = 1.0f;
    }
}

void Map::on_window_resize(const Event::WindowResize& event)
{
    m_map_origin.x = static_cast<float>(event.width) / 2.0f;
    m_map_origin.y = static_cast<float>(event.height) / 2.0f;
}

std::optional<HexTile> Map::get_selected_hex() {
    if (m_selected_hex.has_value())  
        return m_map[m_selected_hex.value()];
    return std::nullopt;
}

void Map::draw_hex(const HexTile& hex) const
{
    const Vector2f pixel = (Vector2f {
        HEX_SIZE * (std::numbers::sqrt3_v<float> * static_cast<float>(hex.q()) + std::numbers::sqrt3_v<float> / 2.0f * static_cast<float>(hex.r())),
        HEX_SIZE * (3.0f / 2.0f * static_cast<float>(hex.r()))
    } + m_map_origin) * m_map_scale + m_map_offset;

    std::array<Vector2f, 6> corners{};
    for (int i = 0; i < 6; i++)
    {
        const float angle = 2.0f * std::numbers::pi_v<float> * (static_cast<float>(i) + 0.5f) / 6.0f;
        corners[i].x = pixel.x + HEX_SIZE * m_map_scale * std::cos(angle);
        corners[i].y = pixel.y + HEX_SIZE * m_map_scale * std::sin(angle);
    }

    for (int i = 0; i < 6; i++)
    {
        const int j = (i + 1) % 6;
        SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 0);
        SDL_RenderDrawLine(sdl::g_renderer, static_cast<int>(corners[i].x), static_cast<int>(corners[i].y), static_cast<int>(corners[j].x), static_cast<int>(corners[j].y));
    }

    const Vector2i text_position = { static_cast<int>(pixel.x) - hex.get_text()->get_size().x / 2, static_cast<int>(pixel.y) - hex.get_text()->get_size().y / 2 };
    hex.get_text()->set_position(text_position);
    hex.get_text()->draw();
}

std::optional<size_t> Map::pixel_to_hex(const int x, const int y) const
{
    const Vector2f point {
        (static_cast<float>(x) - m_map_offset.x) / m_map_scale,
        (static_cast<float>(y) - m_map_offset.y) / m_map_scale
    };

    const Vector2f pt = (point - m_map_origin) / HEX_SIZE;

    const float q = (std::numbers::sqrt3_v<float> / 3.0f) * pt.x - (1.0f / 3.0f) * pt.y;
    const float r = (2.0f / 3.0f) * pt.y;
    const float s = -q - r;

    float q_rounded = std::round(q);
    float r_rounded = std::round(r);
    float s_rounded = std::round(s);

    const float q_diff = std::abs(q_rounded - q);
    const float r_diff = std::abs(r_rounded - r);
    const float s_diff = std::abs(s_rounded - s);

    if (q_diff > r_diff && q_diff > s_diff)
        q_rounded = -r_rounded - s_rounded;
    else if (r_diff > s_diff)
        r_rounded = -q_rounded - s_rounded;
    else
        s_rounded = -q_rounded - r_rounded;

    for (size_t i = 0; i < m_map.size(); i++)
    {
        if (m_map[i].q() == static_cast<int>(q_rounded) &&
            m_map[i].r() == static_cast<int>(r_rounded) &&
            m_map[i].s() == static_cast<int>(s_rounded))
        {
            return i;
        }
    }

    return std::nullopt;
}
