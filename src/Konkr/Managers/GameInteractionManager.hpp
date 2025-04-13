#ifndef KONKR_GAME_UI_HPP
#define KONKR_GAME_UI_HPP

#include "Engine/Scenes/SceneObject.hpp"

#include "Konkr/Hex/Map.hpp"
#include "Konkr/Managers/GameManager.hpp"
#include "Konkr/Utils/DecorationMoving.hpp"

class GameInteractionManager final : public SceneObject
{
public:
    GameInteractionManager(Map::SP map, GameManager::SP game_manager);

    void on_mouse_button_down(const Event::MouseButton& event) override;
    void on_mouse_button_up(const Event::MouseButton& event) override;
    void on_mouse_move(const Event::MouseMove& event) override;
    void draw() override;

    using SP = std::shared_ptr<GameInteractionManager>;

private:
    void on_left_mouse_button_down(const Event::MouseButton& event);
    void on_left_mouse_button_up(const Event::MouseButton& event);

    Map::SP m_map;
    GameManager::SP m_game_manager;
    DecorationMoving::SP m_decoration_moving = nullptr;
    bool dragging = false;
};


#endif // KONKR_GAME_UI_HPP
