#include "Game.hpp"

#include <cassert>
#include <SDL.h>

#include "Logs.hpp"
#include "Scenes/MenuScene.hpp"

bool Game::s_isInit = false;
SDL_Window* Game::s_window = nullptr;
SDL_Renderer* Game::s_renderer = nullptr;

Game::Game()
{
    assert(!s_isInit && "Game is already initialized.");
    s_isInit = init();
    if (s_isInit)
    {
        m_windowManager = std::unique_ptr<WindowManager>(new WindowManager(s_window, s_renderer));
        m_eventManager = std::unique_ptr<EventManager>(new EventManager());
        m_timeManager = std::unique_ptr<TimeManager>(new TimeManager());
        m_sceneManager = std::unique_ptr<SceneManager>(new SceneManager());
        m_sceneManager->registerScene<MenuScene>();
    }
}

Game::~Game()
{
    SDL_DestroyRenderer(s_renderer);
    SDL_DestroyWindow(s_window);
    SDL_Quit();
}

int Game::Run() const
{
    if (!s_isInit)
    {
        LogError("Game failed to initialize.");
        return 1;
    }

    while (!EventManager::CloseAppAsked())
    {
        m_timeManager->startFrame();
        SDL_SetRenderDrawColor(s_renderer, 0, 0, 0, 255);
        SDL_RenderClear(s_renderer);

        m_eventManager->pollEvents();
        m_sceneManager->sceneFrame();

        SDL_RenderPresent(s_renderer);
        m_timeManager->endFrame();
    }
    return 0;
}

bool Game::init()
{
    return initSdl() && initWindow() && initRenderer();
}

bool Game::initSdl()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        LogError("SDL_Init failed: {}", SDL_GetError());
        return false;
    }
    return true;
}

bool Game::initWindow()
{
    s_window = SDL_CreateWindow("Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);
    if (s_window == nullptr)
    {
        LogError("SDL_CreateWindow failed: {}", SDL_GetError());
        return false;
    }
    return true;
}

bool Game::initRenderer()
{
    s_renderer = SDL_CreateRenderer(s_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (s_renderer == nullptr)
    {
        LogError("SDL_CreateRenderer failed: {}", SDL_GetError());
        return false;
    }
    return true;
}
