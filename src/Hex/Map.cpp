#include "Hex/Map.hpp"

#include <algorithm>
#include <numbers>

#include "Inputs/Keyboard.hpp"
#include "Managers/TimeManager.hpp"
#include "Managers/WindowManager.hpp"
#include "Utils/Logs.hpp"

const std::unordered_map<SpriteName, float> Map::m_sprite_margin = 
{
    { SpriteName::Tower1,    1.5f },
    { SpriteName::Tower2,    1.5f },
    { SpriteName::CityHall1, 1.5f },
    { SpriteName::CityHall2, 1.5f },
    { SpriteName::Villager,  1.0f },
    { SpriteName::Knight,    1.0f },
    { SpriteName::Soldier,   1.0f }
};

Map::Map(std::set<HexTile, HexTile::Comparator> map)
    : m_map(std::move(map))
{
}

void Map::update()
{
    const float delta_time = TimeManager::get_delta_time();
    if (Keyboard::is_key_pressed(Keyboard::Key::Left))
        m_map_offset.x -= 500 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Right))
        m_map_offset.x += 500 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Up))
        m_map_offset.y -= 500 * delta_time;
    if (Keyboard::is_key_pressed(Keyboard::Key::Down))
        m_map_offset.y += 500 * delta_time;
}

void Map::draw()
{
    draw_background();
    for (const HexTile& hex : m_map)
        draw_hex(hex);
}

void Map::on_mouse_wheel(const Event::MouseWheel& event)
{
    if (event.vertical_delta > 0)
    {
        m_hex_size += 5.0f;
        m_hex_size = std::min(m_hex_size, MAX_HEX_SIZE);
    }
    else if (event.vertical_delta < 0)
    {
        m_hex_size -= 5.0f;
        m_hex_size = std::max(m_hex_size, MIN_HEX_SIZE);
    }
}

void Map::on_mouse_move(const Event::MouseMove& event)
{
    m_hovered_hex = pixel_to_hex(event.x, event.y);
}

void Map::on_mouse_button_down(const Event::MouseButton& event) {
    if (event.button == Mouse::Button::Left)
    {
        try 
        {
            m_selected_hex = pixel_to_hex(event.x, event.y);

            if (m_selected_hex.has_value())
            {
                //logs::message("Hexagone sélectionné: {},{},{}",
                //    m_map[m_selected_hex.value()].q(),
                //    m_map[m_selected_hex.value()].r(),
                //    m_map[m_selected_hex.value()].s());
            }
            else
            {
                m_selected_hex = std::nullopt;
                logs::message("Aucun hexagone sélectionné");
            }
        }
        catch (const std::exception& e) 
        {
            logs::error("Exception lors de la sélection d'un hexagone: {}", e.what());
            m_selected_hex = std::nullopt;
        }
    }
}

void Map::on_key_pressed(const Event::KeyboardButton& event)
{
    if (event.key == Keyboard::Key::R)
    {
        m_map_offset.x = 0.0f;
        m_map_offset.y = 0.0f;
        m_hex_size = INITIAL_HEX_SIZE;
    }
}

void Map::on_window_resize(const Event::WindowResize& event)
{
    m_map_origin.x = static_cast<float>(event.width) / 2.0f;
    m_map_origin.y = static_cast<float>(event.height) / 2.0f;
}

std::optional<HexTile> Map::get_selected_hex() {
    //if (m_selected_hex.has_value())  
    //    return m_map[m_selected_hex.value()];
    return std::nullopt;
}

void Map::draw_background()
{
    const Vector2i size = WindowManager::get_size();
    const Texture::SP& sprite_background = SpriteManager::get_sprite(SpriteName::Background);
    sprite_background->draw({0, 0}, size);
}

void Map::draw_hex(const HexTile& hex) const
{
    const Vector2f center_pixel = get_hex_center_pixel(hex);
    draw_hex_background(hex, center_pixel);

    if (hex.get_decoration() == HexDecoration::None || hex.get_sprite_decoration() == SpriteName::None)
        return;
    draw_hex_foreground(hex, center_pixel);
}

Vector2f Map::get_hex_center_pixel(const HexTile& hex) const
{
    static constexpr float f0 = std::numbers::sqrt3_v<float>;
    static constexpr float f1 = std::numbers::sqrt3_v<float> / 2.0f;
    static constexpr float f2 = 0.0f;
    static constexpr float f3 = 3.0f / 2.0f;
    return {
        ((f0 * static_cast<float>(hex.q()) + f1 * static_cast<float>(hex.r())) * m_hex_size + m_map_origin.x - m_map_offset.x),
        ((f2 * static_cast<float>(hex.q()) + f3 * static_cast<float>(hex.r())) * m_hex_size + m_map_origin.y - m_map_offset.y)
    };
}

void Map::draw_hex_background(const HexTile& hex, const Vector2f& center_pixel) const
{
    const Vector2i pixel_top_left {
        center_pixel.x - std::numbers::sqrt3_v<float> * m_hex_size / 2.0f,
        center_pixel.y - m_hex_size
    };
    const Vector2i size {
        std::ceil(std::numbers::sqrt3_v<float> * m_hex_size) + 1.0f,
        std::ceil(2 * m_hex_size) + 1.0f
    };
    const Texture::SP& sprite_tile = SpriteManager::get_sprite(hex.get_sprite_tile());
    sprite_tile->draw(pixel_top_left, size);
}

void Map::draw_hex_foreground(const HexTile& hex, const Vector2f& center_pixel) const
{
    const Texture::SP& sprite_decoration = SpriteManager::get_sprite(hex.get_sprite_decoration());
    Vector2f decoration_size = sprite_decoration->get_size().to<float>();
    const float factor = m_sprite_margin.at(hex.get_sprite_decoration());

    const Vector2f max_size{ std::numbers::sqrt3_v<float> * m_hex_size * factor, m_hex_size * factor };
    const float scale = std::min(max_size.x / decoration_size.x, max_size.y / decoration_size.y);
    decoration_size *= scale;

    const Vector2i decoration_top_left = (center_pixel - decoration_size / 2.0f).to<int>();
    sprite_decoration->draw(decoration_top_left, decoration_size.to<int>());
}

std::optional<size_t> Map::pixel_to_hex(const int x, const int y) const
{
    const Vector2f point {
        (static_cast<float>(x) - m_map_offset.x),
        (static_cast<float>(y) - m_map_offset.y)
    };

    const Vector2f pt = (point - m_map_origin) / m_hex_size;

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

    //for (size_t i = 0; i < m_map.size(); i++)
    //{
    //    if (m_map[i].q() == static_cast<int>(q_rounded) &&
    //        m_map[i].r() == static_cast<int>(r_rounded) &&
    //        m_map[i].s() == static_cast<int>(s_rounded))
    //    {
    //        return i;
    //    }
    //}

    return std::nullopt;
}
