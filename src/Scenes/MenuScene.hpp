#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include "Scenes/Scene.hpp"

class MenuScene final : public Scene
{
public:
    void Update() override;
    void Draw() override;
};

#endif // PROJECT_MENU_SCENE_HPP