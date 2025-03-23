#include "Managers/SceneManager.hpp"

SceneManager* SceneManager::s_instance = nullptr;

SceneManager::SceneManager()
{
    s_instance = this;
}

void SceneManager::scene_frame() const
{
    m_current_scene->update();
    m_current_scene->draw();
}

void SceneManager::dispatch_event(const Event& event)
{
    if (event.is<Event::MouseButton>())
    {
        if (event.get<Event::MouseButton>().state == Event::State::Pressed)
            s_instance->m_current_scene->on_mouse_button_down(event.get<Event::MouseButton>());
        else if (event.get<Event::MouseButton>().state == Event::State::Released)
            s_instance->m_current_scene->on_mouse_button_up(event.get<Event::MouseButton>());
    }
    else if (event.is<Event::KeyboardButton>())
    {
        if (event.get<Event::KeyboardButton>().state == Event::State::Pressed)
            s_instance->m_current_scene->on_key_pressed(event.get<Event::KeyboardButton>());
        else if (event.get<Event::KeyboardButton>().state == Event::State::Released)
            s_instance->m_current_scene->on_key_released(event.get<Event::KeyboardButton>());
    }
    else if (event.is<Event::MouseWheel>())
        s_instance->m_current_scene->on_mouse_wheel(event.get<Event::MouseWheel>());
    else if (event.is<Event::MouseMove>())
        s_instance->m_current_scene->on_mouse_move(event.get<Event::MouseMove>());
}
