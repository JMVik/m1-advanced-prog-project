#include "Managers/SceneManager.hpp"

#include <cassert>

std::vector<Scene::UP> SceneManager::s_scenes = {};
Scene* SceneManager::s_current_scene = nullptr;

void SceneManager::scene_frame()
{
    assert(s_current_scene != nullptr && "No scene to render");
    s_current_scene->update();
    s_current_scene->draw();
}
