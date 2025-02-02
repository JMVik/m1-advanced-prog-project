#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include <memory>

#include "Scenes/Scene.hpp"

class MenuScene final : public Scene
{
public:
    void Update() override;
    void Draw() override;

    using UP = std::unique_ptr<MenuScene>;
};

#endif // PROJECT_MENU_SCENE_HPP
