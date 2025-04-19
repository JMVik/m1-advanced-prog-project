#include "Konkr/Konkr.hpp"

#include "Konkr/Scenes/MenuScene.hpp"
#include "Konkr/Scenes/GameScene.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Engine/Utils/Timer.hpp"

Konkr::Konkr()
{
    //GuiManager::debug_mode = true;
    m_game_sprite_sheet = Texture::load_image(constants::path_game_sprite_sheet);
    m_ui_sprite_sheet = Texture::load_image(constants::path_ui_sprite_sheet);

    m_resource_manager->load_sprites(m_game_sprite_sheet, constants::game_sprite_rects);
    m_resource_manager->load_sprites(m_ui_sprite_sheet, constants::ui_sprite_rects);
    m_resource_manager->load_font(constants::main_font, constants::path_font);

    Cursor::register_cursor(Cursor::Type::Idle, ResourceManager::get_sprite(sprite_names::ui_cursor_idle));
    Cursor::register_cursor(Cursor::Type::Clickable, ResourceManager::get_sprite(sprite_names::ui_cursor_clickable));
    Cursor::register_cursor(Cursor::Type::Dragging, ResourceManager::get_sprite(sprite_names::ui_cursor_dragging));

    m_scene_manager->register_scene<MenuScene>();
    m_scene_manager->register_scene<GameScene>();
    SceneManager::change_scene(0);

    m_timer.set_delay(1.0f);
    m_timer.set_callback([]
    {
        WindowManager::change_title(std::format("Konkr | {} fps", static_cast<int>(1.0f / TimeManager::get_delta_time())));
    });
}

void Konkr::frame()
{
    m_timer.update();
}
