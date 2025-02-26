template<class T> requires(std::derived_from<T, Scene>)
void SceneManager::register_scene()
{
    s_scenes.push_back(std::make_unique<T>());
    if (s_current_scene == nullptr)
        s_current_scene = s_scenes.back().get();
    s_scenes.back()->init();
}