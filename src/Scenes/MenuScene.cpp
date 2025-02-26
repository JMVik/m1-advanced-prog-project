#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Sdl.hpp"

void MenuScene::init()
{
    SDL_Surface* surface = TTF_RenderText_Solid(sdl::g_font, "Bonjour", { 255, 255, 255, 255 });
    if (surface == nullptr)
    {
        logs::error("TTF_RenderText_Solid failed: {}", TTF_GetError());
        return;
    }
    m_texture = SDL_CreateTextureFromSurface(sdl::g_renderer, surface);
    if (m_texture == nullptr)
    {
        logs::error("SDL_CreateTextureFromSurface failed: {}", SDL_GetError());
        return;
    }
    SDL_FreeSurface(surface);
    int text_width, text_height;
    SDL_QueryTexture(m_texture, nullptr, nullptr, &text_width, &text_height);
    m_dest_rect = {
        (1280 - text_width) / 2,
        (720 - text_height) / 2,
        text_width,
        text_height
    };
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
    constexpr SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(sdl::g_renderer, &square_rect);

    SDL_RenderCopy(sdl::g_renderer, m_texture, nullptr, &m_dest_rect);
}
