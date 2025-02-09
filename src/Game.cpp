#include "Game.hpp"

#include "Utils/SdlGraphics.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Managers/TimeManager.hpp"
#include "Managers/WindowManager.hpp"
#include "Scenes/MenuScene.hpp"

Game::Game()
{
    m_is_init = sdl_graphics::init();
}

Game::~Game()
{
    sdl_graphics::quit();
}

int Game::run() const
{
    if (!m_is_init)
        return -1;

    SceneManager::register_scene<MenuScene>();

    while (!EventManager::close_app_asked())
    {
        TimeManager::start_frame();
        WindowManager::clear();

        EventManager::poll_events();
        SceneManager::scene_frame();

        WindowManager::display();
        TimeManager::end_frame();
    }

    return 0;
}
