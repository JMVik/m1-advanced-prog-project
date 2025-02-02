template<class T> requires(std::derived_from<T, Scene>)
void SceneManager::registerScene()
{
    m_scenes.push_back(std::make_unique<T>());
    if (m_currentScene == nullptr)
        m_currentScene = m_scenes.back().get();
}