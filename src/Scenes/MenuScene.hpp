#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include "Scenes/Scene.hpp"
#include "Ui/GuiText.hpp"
#include "Hex/Map.hpp"

class MenuScene final : public Scene
{
public:
    void init() override;
    void update() override;
    void draw() override;

    void on_mouse_button_down(const Event::MouseButton& event) override;
    void on_mouse_button_up(const Event::MouseButton& event) override;
    void on_key_pressed(const Event::KeyboardButton& event) override;
    void on_mouse_wheel(const Event::MouseWheel& event) override;

private:
    GuiText::SP m_text;
    Map m_map{ 64 };
};

#endif // PROJECT_MENU_SCENE_HPP