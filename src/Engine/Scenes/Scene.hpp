#ifndef ENGINE_SCENE_HPP
#define ENGINE_SCENE_HPP

#include <memory>
#include <vector>

#include "Engine/Event.hpp"
#include "Engine/Scenes/SceneObject.hpp"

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
    virtual void update();
    virtual void draw();
    virtual void on_mouse_button_down(const Event::MouseButton& event);
    virtual void on_mouse_button_up(const Event::MouseButton& event);
    virtual void on_mouse_move(const Event::MouseMove& event);
    virtual void on_key_pressed(const Event::KeyboardButton& event);
    virtual void on_key_released(const Event::KeyboardButton& event);
    virtual void on_mouse_wheel(const Event::MouseWheel& event);
    virtual void on_window_resize(const Event::WindowResize& event);

    using UP = std::unique_ptr<Scene>;

protected:
    template<typename T, typename... Args>
    std::shared_ptr<T> create_scene_object(Args&&... args) requires std::derived_from<T, SceneObject>;

private:
    std::vector<SceneObject::SP> m_scene_objects;
};

#include "Engine/Scenes/Scene.inl"

#endif // ENGINE_SCENE_HPP