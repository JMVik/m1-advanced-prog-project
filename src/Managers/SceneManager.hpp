#ifndef PROJECT_SCENE_MANAGER_HPP
#define PROJECT_SCENE_MANAGER_HPP

#include <memory>
#include <vector>

#include "Scenes/Scene.hpp"

class SceneManager
{
public:
    SceneManager() = delete;

private:
    template<class T> requires(std::derived_from<T, Scene>) static void register_scene();
    static void scene_frame();

    static std::vector<Scene::UP> s_scenes;
    static Scene* s_current_scene;

    friend class Game;
};

#include "Managers/SceneManager.inl"

#endif // PROJECT_SCENE_MANAGER_HPP