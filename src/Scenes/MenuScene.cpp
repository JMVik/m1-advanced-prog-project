#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SpriteManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Sdl.hpp"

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
    Event event;
    if (EventManager::is_mouse_button_down(event))
    {
        const Event::MouseButton& mouse_event = event.get<Event::MouseButton>();
        logs::message("Mouse pressed @ {} {}", mouse_event.x, mouse_event.y);
    }
    if (EventManager::is_mouse_button_up(event))
    {
        const Event::MouseButton& mouse_event = event.get<Event::MouseButton>();
        logs::message("Mouse released @ {} {}", mouse_event.x, mouse_event.y);
    }

    if (EventManager::is_key_pressed(event, Keyboard::Key::Left))
        m_map_offset.x -= 10;
    if (EventManager::is_key_pressed(event, Keyboard::Key::Right))
        m_map_offset.x += 10;
    if (EventManager::is_key_pressed(event, Keyboard::Key::Up))
        m_map_offset.y -= 10;
    if (EventManager::is_key_pressed(event, Keyboard::Key::Down))
        m_map_offset.y += 10;

    if (EventManager::mouse_wheel_scrolled(event))
    {
        const Event::MouseWheel& mouse_wheel = event.get<Event::MouseWheel>();
        if (mouse_wheel.vertical_delta > 0)
            m_map_scale = std::min(m_map_scale + 0.1f, 2.0f);
        else if (mouse_wheel.vertical_delta < 0)
            m_map_scale = std::max(m_map_scale - 0.1f, 0.5f);
    }
}

void MenuScene::draw()
{
    //constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    //SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 255);
    //SDL_RenderFillRect(sdl::g_renderer, &square_rect);

    //m_text->draw();
    //SpriteManager::get_sprite(0)->draw({ 200, 200 });

    const Vector2f& size = layout_pointy_hex.size();
    std::vector<Vector2f> corners(6);
    for (const Hex& hex : m_map)
    {
        const int q = hex.q();
        const int r = hex.r();
        const int s = hex.s();
        const Vector2f base_pixel = Vector2f {
            size.x * (std::numbers::sqrt3_v<float> * static_cast<float>(q) + std::numbers::sqrt3_v<float> / 2.0f * static_cast<float>(r)),
            size.y * (3.0f / 2.0f * static_cast<float>(r))
        } + layout_pointy_hex.origin();

        const Vector2f pixel {
            base_pixel.x * m_map_scale + m_map_offset.x,
            base_pixel.y * m_map_scale + m_map_offset.y
        };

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
