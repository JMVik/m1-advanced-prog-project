#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SpriteManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Utils.hpp"

void MenuScene::init()
{
    m_text = std::make_shared<GuiText>("Bonjour");
    m_text->set_position({ 100, 100 });

    m_map.reserve(64);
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

void MenuScene::update()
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

void MenuScene::draw()
{
    for (Hex& hex : m_map)
    {
        hex.draw(m_map_offset, m_map_scale);
    }
}

void MenuScene::on_mouse_button_down(const Event::MouseButton& event)
{
    logs::message("Mouse pressed @ {} {}", event.x, event.y);
}

void MenuScene::on_mouse_button_up(const Event::MouseButton& event)
{
    logs::message("Mouse released @ {} {}", event.x, event.y);
}

void MenuScene::on_key_pressed(const Event::KeyboardButton& event)
{
    logs::message("Key pressed: {}", utils::keyboard_key_to_string(event.key));
}

void MenuScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    if (event.vertical_delta > 0)
        m_map_scale = std::min(m_map_scale + 0.1f, 2.0f);
    else if (event.vertical_delta < 0)
        m_map_scale = std::max(m_map_scale - 0.1f, 0.5f);
}
