#include "Managers/SceneManager.hpp"

#include <cassert>

#include "WindowManager.hpp"
#include "Utils/Logs.hpp"

SceneManager* SceneManager::s_instance = nullptr;

void SceneManager::change_scene(const int scene_index)
{
    assert(s_instance->s_scenes.size() > static_cast<size_t>(scene_index) && "Scene index must be in range of registered scenes");
    s_instance->m_current_scene = s_instance->s_scenes[scene_index].get();
    logs::message("Changing scene to {}", scene_index);

    const Vector2i window_size = WindowManager::get_size();
    dispatch_event(Event {
        Event::WindowResize {
            .width = window_size.x,
            .height = window_size.y
        }
    });
}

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
    else if (event.is<Event::WindowResize>())
        s_instance->m_current_scene->on_window_resize(event.get<Event::WindowResize>());
}
