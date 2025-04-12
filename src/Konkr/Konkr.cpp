#include "Konkr/Konkr.hpp"

#include "Konkr/Scenes/MenuScene.hpp"
#include "Konkr/Scenes/GameScene.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Engine/Utils/Timer.hpp"

namespace
{
    const std::unordered_map<std::string, Recti> sprite_rects
    {
          { sprite_names::tile1,             Recti {4  , 2  , 120, 140} },
          { sprite_names::tile1_decoration1, Recti {132, 2  , 120, 140} },
          { sprite_names::tile1_decoration2, Recti {260, 2  , 120, 140} },
          { sprite_names::tower1,            Recti {0  , 720, 64 , 112} },
          { sprite_names::city_hall1,        Recti {64 , 720, 96 , 96 } },
          { sprite_names::tile2,             Recti {4  , 146, 120, 140} },
          { sprite_names::tower2,            Recti {160, 720, 64 , 112} },
          { sprite_names::city_hall2,        Recti {224, 720, 96 , 96 } },
          { sprite_names::tile3,             Recti {4  , 290, 120, 140} },
          { sprite_names::villager,          Recti {0  , 912, 80 , 80 } },
          { sprite_names::soldier,           Recti {96 , 912, 80 , 80 } },
          { sprite_names::knight,            Recti {192, 912, 80 , 80 } },
    };
}

Konkr::Konkr()
{
    m_is_init = sdl::init();
    m_sprite_sheet = Texture::load_image(constants::path_sprite_sheet);
    m_window_manager = std::unique_ptr<WindowManager>(new WindowManager);
    m_scene_manager = std::unique_ptr<SceneManager>(new SceneManager);
    m_time_manager = std::unique_ptr<TimeManager>(new TimeManager);
    m_event_manager = std::unique_ptr<EventManager>(new EventManager);
    m_sprite_manager = std::unique_ptr<SpriteManager>(new SpriteManager);
    m_sprite_manager->load_sprites(m_sprite_sheet, sprite_rects);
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
