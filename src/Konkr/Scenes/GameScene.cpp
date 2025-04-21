#include "Konkr/Scenes/GameScene.hpp"

#include "Engine/Managers/EventManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Konkr/IO/MapReader.hpp"
#include "Konkr/Utils/Constants.hpp"

void GameScene::init()
{
    m_map = create_scene_object<Map>();
    m_game_manager = create_scene_object<GameManager>(m_map);
    m_game_ui = create_scene_object<GameInteractionManager>(m_map, m_game_manager);

    const GuiVerticalLayout::SP main_layout = create_layout<GuiVerticalLayout>();

    m_pause_menu = create_widget<GuiPanel>();
    m_pause_menu->set_background_color({0, 0, 0, 128});
    m_pause_menu->set_stretch({ 1.0f, 1.0f });
    m_pause_menu->set_interactable(true);

    const GuiVerticalLayout::SP main_panel_layout = create_layout<GuiVerticalLayout>();
    main_panel_layout->set_stretch({ 1.0f, 1.0f });
    m_pause_menu->set_layout(main_panel_layout);

    const GuiButton::SP button = create_widget<GuiButton>();
    button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    button->set_pref_size({ 144, 48 });
    button->set_text_padding({ 20, 10 });
    button->set_text(ResourceManager::get_font(constants::main_font), "Back to Menu");
    button->set_on_click_callback([]
    {
        SceneManager::change_scene(0);
    });
    main_panel_layout->add_widget(button);
    main_layout->add_widget(m_pause_menu);

    set_layout(main_layout);
}

void GameScene::on_enter()
{
    m_map->set_map(map_reader::read_map(SceneManager::get_scene_data<std::string>(constants::menu_map_selected)));
    m_pause_menu->hide();
    m_pause = false;
    Scene::on_enter();
}

void GameScene::update()
{
    Scene::update();
}

void GameScene::draw()
{
    Scene::draw();
}

void GameScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    if (event.key == Keyboard::Key::Escape)
    {
        m_pause = !m_pause;
        if (m_pause)
            m_pause_menu->show();
        else
            m_pause_menu->hide();
    }
}
