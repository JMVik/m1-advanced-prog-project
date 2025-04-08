#ifndef PROJECT_SCENE_MANAGER_HPP
#define PROJECT_SCENE_MANAGER_HPP

#include <memory>
#include <vector>

#include "Scenes/Scene.hpp"

class SceneManager
{
public:
    static void change_scene(int scene_index);

    using UP = std::unique_ptr<SceneManager>;

private:
    SceneManager();

    template<class T> requires(std::derived_from<T, Scene>) void register_scene();
    void scene_frame() const;

    static void dispatch_event(const Event& event);

    std::vector<Scene::UP> s_scenes;
    Scene* m_current_scene = nullptr;

    static SceneManager* s_instance;
    friend class Game;
    friend class EventManager;
};

#include "Managers/SceneManager.inl"

#endif // PROJECT_SCENE_MANAGER_HPP