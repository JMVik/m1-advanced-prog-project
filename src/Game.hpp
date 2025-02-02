#ifndef PROJECT_GAME_HPP
#define PROJECT_GAME_HPP

#include <SDL.h>

#include "Managers/WindowManager.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Managers/TimeManager.hpp"

class Game
{
public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(const Game&) = delete;
    Game& operator=(Game&&) = delete;

    [[nodiscard]] int Run() const;

private:
    static bool init();
    static bool initSdl();
    static bool initWindow();
    static bool initRenderer();

    static bool s_isInit;
    static SDL_Window* s_window;
    static SDL_Renderer* s_renderer;

    WindowManager::UP m_windowManager;
    EventManager::UP m_eventManager;
    SceneManager::UP m_sceneManager;
    TimeManager::UP m_timeManager;
};

#endif // PROJECT_GAME_HPP