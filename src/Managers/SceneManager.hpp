#ifndef PROJECT_SCENE_MANAGER_HPP
#define PROJECT_SCENE_MANAGER_HPP

#include <memory>
#include <vector>

#include "Scenes/Scene.hpp"

class SceneManager
{
public:
    using UP = std::unique_ptr<SceneManager>;

private:
    SceneManager();

    template<class T> requires(std::derived_from<T, Scene>) void registerScene();
    void sceneFrame() const;

    static SceneManager* s_instance;

    std::vector<Scene::UP> m_scenes;
    Scene* m_currentScene = nullptr;

    friend class Game;
};

#include "Managers/SceneManager.inl"

#endif // PROJECT_SCENE_MANAGER_HPP