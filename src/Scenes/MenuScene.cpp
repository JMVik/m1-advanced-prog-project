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

    constexpr int N = 5;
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
        const Event::MouseButtonEvent& mouse_event = event.get<Event::MouseButtonEvent>();
        logs::message("Mouse pressed @ {} {}", mouse_event.x, mouse_event.y);
    }
    if (EventManager::is_mouse_button_up(event))
    {
        const Event::MouseButtonEvent& mouse_event = event.get<Event::MouseButtonEvent>();
        logs::message("Mouse released @ {} {}", mouse_event.x, mouse_event.y);
    }
}

void MenuScene::draw()
{
    //constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    //SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 255);
    //SDL_RenderFillRect(sdl::g_renderer, &square_rect);

    //m_text->draw();
    //SpriteManager::get_sprite(0)->draw({ 200, 200 });

    for (const Hex& hex : m_map)
    {
        const Orientation& M = layout_pointy_hex.orientation();
        Vector2f pixel = M.forward() * layout_pointy_hex.size();
    }
}
