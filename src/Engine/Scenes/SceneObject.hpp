#ifndef ENGINE_SCENE_OBJECT_HPP
#define ENGINE_SCENE_OBJECT_HPP

#include <memory>

#include "Engine/Event.hpp"

class SceneObject
{
public:
    SceneObject() = default;
    virtual ~SceneObject() = default;
    SceneObject(const SceneObject&) = delete;
    SceneObject(SceneObject&&) = delete;
    SceneObject& operator=(const SceneObject&) = delete;
    SceneObject& operator=(SceneObject&&) = delete;

    virtual void update() {}
    virtual void draw() {}
    virtual void on_key_pressed(const Event::KeyboardButton&) {}
    virtual void on_key_released(const Event::KeyboardButton&) {}
    virtual void on_mouse_button_down(const Event::MouseButton&) {}
    virtual void on_mouse_button_up(const Event::MouseButton&) {}
    virtual void on_mouse_move(const Event::MouseMove&) {}
    virtual void on_mouse_wheel(const Event::MouseWheel&) {}
    virtual void on_window_resize(const Event::WindowResize& event) {}

    using SP = std::shared_ptr<SceneObject>;
};

#endif // ENGINE_SCENE_OBJECT_HPP