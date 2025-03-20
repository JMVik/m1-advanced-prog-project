#include "Hex/Map.hpp"

#include "Inputs/Keyboard.hpp"
#include "Managers/TimeManager.hpp"

Map::Map(const int hex_number)
{
    m_map.reserve(hex_number);
    constexpr int N = 5;
    for (int q = -N; q <= N; q++)
    {
        const int r1 = std::max(-N, -q - N);
        const int r2 = std::min(N, -q + N);
        for (int r = r1; r <= r2; r++)
        {
            m_map.emplace_back(q, r, -q - r);
        }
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
    if (Keyboard::is_key_pressed(Keyboard::Key::Z))
        m_map_scale = std::min(2.0f, m_map_scale + 0.1f * delta_time * 10);
    if (Keyboard::is_key_pressed(Keyboard::Key::W))
        m_map_scale = std::max(0.5f, m_map_scale - 0.1f * delta_time * 10);
}

void Map::draw()
{
    for (Hex& hex : m_map)
    {
        hex.draw(m_map_offset, m_map_scale);
    }
}
