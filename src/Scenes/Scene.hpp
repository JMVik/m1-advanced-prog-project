#ifndef PROJECT_SCENE_HPP
#define PROJECT_SCENE_HPP

#include <memory>

#include "Event.hpp"

class Scene
{
public:
    Scene() = default;
    virtual ~Scene() = default;
    Scene(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene& operator=(Scene&&) = delete;

    virtual void init() {}
    virtual void update() {}
    virtual void draw() {}
    virtual void on_mouse_button_down(const Event::MouseButton&) {}
    virtual void on_mouse_button_up(const Event::MouseButton&) {}
    virtual void on_key_pressed(const Event::KeyboardButton&) {}
    virtual void on_key_released(const Event::KeyboardButton&) {}
    virtual void on_mouse_wheel(const Event::MouseWheel&) {}

    using UP = std::unique_ptr<Scene>;
};

#endif // PROJECT_SCENE_HPP