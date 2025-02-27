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
    SDL_Rect square_rect{ 50, 50, 100, 100 };
    SDL_SetRenderDrawColor(sdl::g_renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(sdl::g_renderer, &square_rect);

    m_text->draw();
    const Texture::SP texture = SpriteManager::get_sprite(0);
    square_rect = { 200, 200, texture->get_size().x, texture->get_size().y };
    SDL_RenderCopy(sdl::g_renderer, texture->get(), nullptr, &square_rect);
}
