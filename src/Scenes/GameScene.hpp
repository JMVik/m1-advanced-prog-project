#ifndef PROJECT_GAME_SCENE_HPP
#define PROJECT_GAME_SCENE_HPP

#include "Scenes/Scene.hpp"
#include "Hex/Map.hpp"
#include "Managers/GameManager.hpp"
#include "Ui/GuiText.hpp"

class GameScene : public Scene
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
    Map::SP m_map;
    GameManager::SP m_game_manager;
};

#endif // PROJECT_GAME_SCENE_HPP