#ifndef KONKR_GAME_HPP
#define KONKR_GAME_HPP

#include "Engine/Managers/EventManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/TimeManager.hpp"
#include "Engine/Managers/WindowManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"

class Konkr 
{
public:
    Konkr();
    ~Konkr();
    Konkr(const Konkr&) = delete;
    Konkr(Konkr&&) = delete;
    Konkr& operator=(const Konkr&) = delete;
    Konkr& operator=(Konkr&&) = delete;

    [[nodiscard]] int run() const;

private:
    bool m_is_init = false;
    Texture::SP m_game_sprite_sheet = nullptr;
    Texture::SP m_ui_sprite_sheet = nullptr;
    WindowManager::UP m_window_manager = nullptr;
    SceneManager::UP m_scene_manager = nullptr;
    TimeManager::UP m_time_manager = nullptr;
    EventManager::UP m_event_manager = nullptr;
    ResourceManager::UP m_resource_manager = nullptr;
};

#endif // KONKR_GAME_HPP