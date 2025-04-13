#include "Konkr/Konkr.hpp"

#include "Konkr/Scenes/MenuScene.hpp"
#include "Konkr/Scenes/GameScene.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Engine/Utils/Timer.hpp"

Konkr::Konkr()
{
    m_is_init = sdl::init();
    m_sprite_sheet = Texture::load_image(constants::path_sprite_sheet);
    m_window_manager = std::unique_ptr<WindowManager>(new WindowManager);
    m_scene_manager = std::unique_ptr<SceneManager>(new SceneManager);
    m_time_manager = std::unique_ptr<TimeManager>(new TimeManager);
    m_event_manager = std::unique_ptr<EventManager>(new EventManager);
    m_sprite_manager = std::unique_ptr<SpriteManager>(new SpriteManager);
    m_sprite_manager->load_sprites(m_sprite_sheet, constants::sprite_rects);
}

Konkr::~Konkr()
{
    m_sprite_manager.reset();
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
