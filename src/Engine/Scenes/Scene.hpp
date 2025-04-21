#ifndef ENGINE_SCENE_HPP
#define ENGINE_SCENE_HPP

#include <memory>
#include <vector>

#include "Engine/Events/IEventHandler.hpp"
#include "Engine/Scenes/SceneObject.hpp"
#include "Engine/Managers/GuiManager.hpp"

class Scene : public IEventHandler
{
public:
    Scene() = default;
    ~Scene() override = default;
    Scene(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene& operator=(Scene&&) = delete;

    virtual void init() {}
    virtual void on_enter();
    virtual void update();
    virtual void draw();
    static void quit_game();

    using UP = std::unique_ptr<Scene>;

protected:
    template<typename T, typename... Args> requires(std::derived_from<T, SceneObject>) std::shared_ptr<T> create_scene_object(Args&&... args);
    template<typename T, typename... Args> requires(std::derived_from<T, GuiWidget>) std::shared_ptr<T> create_widget(Args&&... args);
    template<typename T, typename... Args> requires(std::derived_from<T, GuiLayout>) std::shared_ptr<T> create_layout(Args&&... args);
    void set_layout(const GuiLayout::SP& layout);

    void on_mouse_button_down(const Event::MouseButton& event) override;
    void on_mouse_button_up(const Event::MouseButton& event) override;
    void on_mouse_move(const Event::MouseMove& event) override;
    void on_key_pressed(const Event::KeyboardButton& event) override;
    void on_key_released(const Event::KeyboardButton& event) override;
    void on_mouse_wheel(const Event::MouseWheel& event) override;
    void on_window_resize(const Event::WindowResize& event) override;

private:
    std::vector<SceneObject::SP> m_scene_objects;
    GuiManager m_gui_manager{};

    friend class SceneManager;
};

#include "Engine/Scenes/Scene.inl"

#endif // ENGINE_SCENE_HPP