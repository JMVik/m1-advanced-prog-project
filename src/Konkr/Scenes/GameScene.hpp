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
    void on_enter() override;

    void on_key_pressed(const Event::KeyboardButton& event) override;
    void init_game_ui(const GuiVerticalLayout::SP& main_layout);
    void init_pause_menu(const GuiVerticalLayout::SP& main_layout);

private:
    void setup_ui();
    void toggle_pause_menu();

    GuiPanel::SP m_game_menu = nullptr;
    GuiPanel::SP m_pause_menu = nullptr;
    Map::SP m_map;
    GameManager::SP m_game_manager;
    GameInteractionManager::SP m_game_ui;
    bool m_pause = false;
};

#endif // KONKR_GAME_SCENE_HPP