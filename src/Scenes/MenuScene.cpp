#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/SdlGraphics.hpp"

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
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(sdl_graphics::g_renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(sdl_graphics::g_renderer, &square_rect);
}
