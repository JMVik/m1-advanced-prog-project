#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Inputs/Mouse.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/SdlGraphics.hpp"

void MenuScene::Update()
{
    Event event;
    if (EventManager::is_mouse_button_down(event))
    {
        logs::message("Mouse pressed @ {} {}", event.mouse_button.x, event.mouse_button.y);
    }

    if (Mouse::is_button_down(Mouse::Left))
    {
        logs::message("Mouse left down");
    }

    const Vector2i mouse_pos = Mouse::get_position();
    logs::message("Mouse position: {} {}", mouse_pos.x, mouse_pos.y);

    logs::message("Delta time: {}", TimeManager::get_delta_time());
}

void MenuScene::Draw()
{
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(sdl_graphics::g_renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(sdl_graphics::g_renderer, &square_rect);
}
