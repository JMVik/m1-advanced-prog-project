#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SpriteManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Sdl.hpp"
#include "Utils/Utils.hpp"

void MenuScene::init()
{
    m_text = std::make_shared<GuiText>("Bonjour");
    m_text->set_position({ 100, 100 });

    constexpr int N = 1;
    for (int q = -N; q <= N; q++)
    {
        const int r1 = std::max(-N, -q - N);
        const int r2 = std::min(N, -q + N);
        for (int r = r1; r <= r2; r++)
        {
            m_map.insert(Hex(q, r, -q - r));
        }
    }
}

void MenuScene::update()
{
    if (Keyboard::is_key_pressed(Keyboard::Key::Left))
        m_map_offset.x -= 200 * TimeManager::get_delta_time();
    if (Keyboard::is_key_pressed(Keyboard::Key::Right))
        m_map_offset.x += 200 * TimeManager::get_delta_time();
    if (Keyboard::is_key_pressed(Keyboard::Key::Up))
        m_map_offset.y -= 200 * TimeManager::get_delta_time();
    if (Keyboard::is_key_pressed(Keyboard::Key::Down))
        m_map_offset.y += 200 * TimeManager::get_delta_time();
}

void MenuScene::draw()
{
    const Vector2f& size = layout_pointy_hex.size();
    std::vector<Vector2f> corners(6);
    for (const Hex& hex : m_map)
    {
        const int q = hex.q();
        const int r = hex.r();
        const Vector2f pixel = (Vector2f {
            size.x * (std::numbers::sqrt3_v<float> * static_cast<float>(q) + std::numbers::sqrt3_v<float> / 2.0f * static_cast<float>(r)),
            size.y * (3.0f / 2.0f * static_cast<float>(r))
        } + layout_pointy_hex.origin()) * m_map_scale + m_map_offset;

        for (int i = 0; i < 6; i++)
        {
            const float angle = 2.0f * std::numbers::pi_v<float> * (static_cast<float>(i) + 0.5f) / 6.0f;
            corners[i] = {
                pixel.x + size.x * m_map_scale * std::cos(angle),
                pixel.y + size.y * m_map_scale * std::sin(angle)
            };
        }

        for (int i = 0; i < 6; i++)
        {
            const int j = (i + 1) % 6;
            SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 0);
            SDL_RenderDrawLine(sdl::g_renderer, static_cast<int>(corners[i].x), static_cast<int>(corners[i].y), static_cast<int>(corners[j].x), static_cast<int>(corners[j].y));
        }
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
