#ifndef PROJECT_MENU_SCENE_HPP
#define PROJECT_MENU_SCENE_HPP

#include "Scenes/Scene.hpp"
#include "Ui/GuiText.hpp"
#include "Hex/Hex.hpp"

#include <unordered_set>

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
    std::unordered_set<Hex, Hex::Hash> m_map;
    Vector2f m_map_offset{};
    float m_map_scale{1.0f};
};

#endif // PROJECT_MENU_SCENE_HPP