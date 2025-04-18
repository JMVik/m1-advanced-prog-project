#include "Konkr/Konkr.hpp"

#include "Konkr/Scenes/MenuScene.hpp"
#include "Konkr/Scenes/GameScene.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Engine/Utils/Timer.hpp"

Konkr::Konkr()
{
    m_is_init = sdl::init();
    m_game_sprite_sheet = Texture::load_image(constants::path_game_sprite_sheet);
    m_ui_sprite_sheet = Texture::load_image(constants::path_ui_sprite_sheet);
    m_window_manager = std::make_unique<WindowManager>();
    m_scene_manager = std::make_unique<SceneManager>();
    m_time_manager = std::make_unique<TimeManager>();
    m_event_manager = std::make_unique<EventManager>();
    m_resource_manager = std::make_unique<ResourceManager>();
    m_resource_manager->load_sprites(m_game_sprite_sheet, constants::game_sprite_rects);
    m_resource_manager->load_sprites(m_ui_sprite_sheet, constants::ui_sprite_rects);
    m_resource_manager->load_font(constants::main_font, constants::path_font);
}

Konkr::~Konkr()
{
    m_resource_manager.reset();
    sdl::quit();
}

int Konkr::run() const
{
    if (!m_is_init)
        return -1;

    m_scene_manager->register_scene<MenuScene>();
    m_scene_manager->register_scene<GameScene>();
    SceneManager::change_scene(0);

    Timer timer { 1.0f, []
    {
        WindowManager::change_title(std::format("Konkr | {} fps", static_cast<int>(1.0f / TimeManager::get_delta_time())));
    }};

    while (!EventManager::close_app_asked())
    {
        m_time_manager->start_frame();
        m_window_manager->clear();

        timer.update();

        m_event_manager->poll_events();
        m_scene_manager->scene_frame();

        m_window_manager->display();
        m_time_manager->end_frame();
    }

    return 0;
}
