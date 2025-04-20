#ifndef KONKR_MENU_SCENE_HPP
#define KONKR_MENU_SCENE_HPP

#include "Engine/Scenes/Scene.hpp"

class MenuScene final : public Scene
{
public:
    void init() override;
    void update() override;
    void draw() override;

    void on_window_resize(const Event::WindowResize& event) override;

private:
    Recti m_background_rect{};
    static constexpr Color s_background_color = { 70, 160, 221, 255 };
};

#endif // KONKR_MENU_SCENE_HPP