#include "Hex/Map.hpp"

#include <numbers>

#include "Inputs/Keyboard.hpp"
#include "Managers/TimeManager.hpp"
#include "Utils/Logs.hpp"

Map::Map(const int hex_number)
{
    m_map.reserve(hex_number);
    constexpr int N = 5;
    for (int q = -N; q <= N; q++)
    {
        const int r1 = std::max(-N, -q - N);
        const int r2 = std::min(N, -q + N);
        for (int r = r1; r <= r2; r++)
            m_map.emplace_back(q, r, -q - r);
    }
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
    for (Hex& hex : m_map)
        hex.draw(m_map_offset, m_map_scale);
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

    if (m_hovered_hex.has_value())
    {
        logs::message("Hexagone survolé: {},{},{}",
            m_map[m_hovered_hex.value()].q(),
            m_map[m_hovered_hex.value()].r(),
            m_map[m_hovered_hex.value()].s());
    }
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

std::optional<Hex> Map::get_selected_hex() {
    if (m_selected_hex.has_value()) {
        return m_map[m_selected_hex.value()];
    }
    return std::nullopt;
}

std::optional<size_t> Map::pixel_to_hex(int x, int y) const {
    Vector2f point{static_cast<float>(x), static_cast<float>(y)};
    point = Vector2f{
        (point.x - m_map_offset.x) / m_map_scale,
        (point.y - m_map_offset.y) / m_map_scale
    };

    const Vector2f& size = layout_pointy_hex.size();
    const Vector2f& origin = layout_pointy_hex.origin();
    Vector2f pt = {
        (point.x - origin.x) / size.x,
        (point.y - origin.y) / size.y
    };

    float q = (std::numbers::sqrt3_v<float> / 3.0f) * pt.x - (1.0f / 3.0f) * pt.y;
    float r = (2.0f / 3.0f) * pt.y;
    float s = -q - r;

    float q_rounded = std::round(q);
    float r_rounded = std::round(r);
    float s_rounded = std::round(s);

    float q_diff = std::abs(q_rounded - q);
    float r_diff = std::abs(r_rounded - r);
    float s_diff = std::abs(s_rounded - s);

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
