#ifndef KONKR_MENU_SCENE_HPP
#define KONKR_MENU_SCENE_HPP

#include "Engine/Scenes/Scene.hpp"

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
};

#endif // KONKR_MENU_SCENE_HPP