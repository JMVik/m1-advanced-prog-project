#ifndef PROJECT_GAME_HPP
#define PROJECT_GAME_HPP

#include "Managers/EventManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Managers/WindowManager.hpp"
#include "Managers/SpriteManager.hpp"

class Game 
{
public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(const Game&) = delete;
    Game& operator=(Game&&) = delete;

    [[nodiscard]] int run() const;

private:
    bool m_is_init = false;
    WindowManager::UP m_window_manager = nullptr;
    SceneManager::UP m_scene_manager = nullptr;
    TimeManager::UP m_time_manager = nullptr;
    EventManager::UP m_event_manager = nullptr;
    SpriteManager::UP m_sprite_manager = nullptr;
};

#endif // PROJECT_GAME_HPP