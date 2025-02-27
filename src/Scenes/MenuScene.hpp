#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include "Scenes/Scene.hpp"
#include "Ui/GuiText.hpp"

class MenuScene final : public Scene
{
public:
    void init() override;
    void update() override;
    void draw() override;

private:
    GuiText::SP m_text;
};

#endif // PROJECT_MENU_SCENE_HPP