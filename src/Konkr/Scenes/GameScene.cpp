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

    setup_ui();
}

void GameScene::on_enter()
{
    m_map->set_map(map_reader::read_map(SceneManager::get_scene_data<std::string>(constants::menu_map_selected)));
    m_pause_menu->hide();
    m_game_menu->show();
    m_pause = false;
    Scene::on_enter();
}

void GameScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    if (event.key == Keyboard::Key::Escape)
        toggle_pause_menu();
}

void GameScene::setup_ui()
{
    const GuiVerticalLayout::SP main_layout = create_layout<GuiVerticalLayout>();
    init_game_ui(main_layout);
    init_pause_menu(main_layout);
    set_layout(main_layout);
}

void GameScene::toggle_pause_menu()
{
    m_pause = !m_pause;
    if (m_pause)
    {
        m_pause_menu->show();
        m_game_menu->hide();
    }
    else
    {
        m_pause_menu->hide();
        m_game_menu->show();
    }
}


void GameScene::init_game_ui(const GuiVerticalLayout::SP& main_layout)
{
    m_game_menu = create_widget<GuiPanel>();
    m_game_menu->set_stretch({ 1.0f, 1.0f });
    main_layout->add_widget(m_game_menu);

    const GuiVerticalLayout::SP game_menu_layout = create_layout<GuiVerticalLayout>();
    game_menu_layout->set_stretch({ 1.0f, 1.0f });
    m_game_menu->set_layout(game_menu_layout);

    const GuiPanel::SP top_panel = create_widget<GuiPanel>();
    top_panel->set_stretch({ 1.0f, 0.1f });
    game_menu_layout->add_widget(top_panel);

    const GuiHorizontalLayout::SP game_menu_top_layout = create_layout<GuiHorizontalLayout>();
    game_menu_top_layout->set_stretch({ 1.0f, 1.0f });
    game_menu_top_layout->set_horizontal_start(Horizontal::Left);
    game_menu_top_layout->set_offset_start_items({ 20, 0 });
    top_panel->set_layout(game_menu_top_layout);

    const GuiButton::SP settings_button = create_widget<GuiButton>();
    settings_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_gearwheel));
    settings_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_gearwheel_hovered));
    settings_button->set_pref_size({ 32, 32 });
    settings_button->set_on_click_callback([this] { toggle_pause_menu(); });
    game_menu_top_layout->add_widget(settings_button);

    const GuiPanel::SP middle_panel = create_widget<GuiPanel>();
    middle_panel->set_stretch({ 1.0f, 0.8f });
    game_menu_layout->add_widget(middle_panel);

    const GuiPanel::SP bottom_panel = create_widget<GuiPanel>();
    bottom_panel->set_background_color({ 0, 0, 0, 64 });
    bottom_panel->set_stretch({ 1.0f, 0.1f });
    game_menu_layout->add_widget(bottom_panel);
}

void GameScene::init_pause_menu(const GuiVerticalLayout::SP& main_layout)
{
    m_pause_menu = create_widget<GuiPanel>();
    m_pause_menu->set_background_color({ 0, 0, 0, 128 });
    m_pause_menu->set_stretch({ 1.0f, 1.0f });
    m_pause_menu->set_interactable(true);
    main_layout->add_widget(m_pause_menu);

    const GuiVerticalLayout::SP main_panel_layout = create_layout<GuiVerticalLayout>();
    main_panel_layout->set_stretch({ 1.0f, 1.0f });
    m_pause_menu->set_layout(main_panel_layout);

    const GuiButton::SP button = create_widget<GuiButton>();
    button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    button->set_pref_size({ 144, 48 });
    button->set_text_padding({ 20, 10 });
    button->set_text(ResourceManager::get_font(constants::main_font), "Back to Menu");
    button->set_on_click_callback([] { SceneManager::change_scene(0); });
    main_panel_layout->add_widget(button);
}
