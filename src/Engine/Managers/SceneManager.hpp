#ifndef ENGINE_SCENE_MANAGER_HPP
#define ENGINE_SCENE_MANAGER_HPP

#include <memory>
#include <vector>
#include <any>

#include "Engine/Scenes/Scene.hpp"

class SceneManager
{
public:
    SceneManager();

    static void change_scene(int scene_index);
    template <typename T> static void set_scene_data(const std::string& key, const T& value);
    template <typename T> static T get_scene_data(const std::string& key);

    template<class T> requires(std::derived_from<T, Scene>) void register_scene();

    using UP = std::unique_ptr<SceneManager>;

private:
    void scene_frame() const;

    static void dispatch_event(const Event& event);

    std::vector<Scene::UP> s_scenes;
    Scene* m_current_scene = nullptr;
    std::unordered_map<std::string, std::any> m_scene_data;

    static SceneManager* s_instance;

    friend class EventManager;
    friend class Game;
};

#include "Engine/Managers/SceneManager.inl"

#endif // ENGINE_SCENE_MANAGER_HPP