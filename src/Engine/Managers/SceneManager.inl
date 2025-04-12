template<class T> requires(std::derived_from<T, Scene>)
void SceneManager::register_scene()
{
    s_scenes.push_back(std::make_unique<T>());
    s_scenes.back()->init();
}