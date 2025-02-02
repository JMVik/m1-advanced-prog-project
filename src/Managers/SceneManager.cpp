#include "Managers/SceneManager.hpp"

#include <cassert>

SceneManager* SceneManager::s_instance = nullptr;

SceneManager::SceneManager()
{
    assert(s_instance == nullptr && "Only one instance of SceneManager can be created at a time.");
    s_instance = this;
}

void SceneManager::sceneFrame() const
{
    m_currentScene->Update();
    m_currentScene->Draw();
}
