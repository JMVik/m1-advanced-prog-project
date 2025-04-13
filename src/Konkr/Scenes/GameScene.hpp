#ifndef KONKR_GAME_SCENE_HPP
#define KONKR_GAME_SCENE_HPP

#include "Engine/Scenes/Scene.hpp"
#include "Konkr/Hex/Map.hpp"
#include "Konkr/Managers/GameManager.hpp"
#include "Konkr/Managers/GameInteractionManager.hpp"

class GameScene final : public Scene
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
    Map::SP m_map;
    GameManager::SP m_game_manager;
    GameInteractionManager::SP m_game_ui;
};

#endif // KONKR_GAME_SCENE_HPP