#ifndef PROJECT_SCENE_HPP
#define PROJECT_SCENE_HPP

#include <memory>

class Scene
{
public:
    Scene() = default;
    virtual ~Scene() = default;
    Scene(const Scene&) = delete;
    Scene(Scene&&) = delete;
    Scene& operator=(const Scene&) = delete;
    Scene& operator=(Scene&&) = delete;

    virtual void Update() {}
    virtual void Draw() {}

    using UP = std::unique_ptr<Scene>;
};

#endif // PROJECT_SCENE_HPP