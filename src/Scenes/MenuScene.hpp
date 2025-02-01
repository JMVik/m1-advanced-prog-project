#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include <memory>

#include "Scene.hpp"

class MenuScene final : public Scene
{
public:
    void Render() override;

    using UP = std::unique_ptr<MenuScene>;
};

#endif // PROJECT_MENU_SCENE_HPP
