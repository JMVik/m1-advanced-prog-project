#include "Managers/SceneManager.hpp"

SceneManager* SceneManager::s_instance = nullptr;

SceneManager::SceneManager()
{
    s_instance = this;
}

void SceneManager::scene_frame() const
{
    m_current_scene->update();
    m_current_scene->draw();
}
