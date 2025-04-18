#ifndef KONKR_MENU_SCENE_HPP
#define KONKR_MENU_SCENE_HPP

#include "Engine/Scenes/Scene.hpp"

class MenuScene final : public Scene
{
public:
    void init() override;
    void update() override;
    void draw() override;
};

#endif // KONKR_MENU_SCENE_HPP