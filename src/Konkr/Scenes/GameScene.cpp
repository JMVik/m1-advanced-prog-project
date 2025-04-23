#include "Konkr/Scenes/GameScene.hpp"

#include "Engine/Managers/EventManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Konkr/IO/MapReader.hpp"
#include "Konkr/Utils/Constants.hpp"
#include "Konkr/Widgets/PauseMenu.hpp"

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
    Scene::on_enter();
}

void GameScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    if (event.key == Keyboard::Key::Escape)
        m_pause_menu->toggle_pause_menu();
}

void GameScene::setup_ui()
{
    const GuiVerticalLayout::SP main_layout = create_layout<GuiVerticalLayout>();
    init_pause_menu(main_layout);
    init_game_ui(main_layout);
    set_layout(main_layout);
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
    top_panel->set_stretch({ 1.0f, 0.075f });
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
    settings_button->set_on_click_callback([this] { m_pause_menu->toggle_pause_menu(); });
    game_menu_top_layout->add_widget(settings_button);

    const GuiPanel::SP middle_panel = create_widget<GuiPanel>();
    middle_panel->set_stretch({ 1.0f, 0.825f });
    game_menu_layout->add_widget(middle_panel);

    const GuiPanel::SP bottom_panel = create_widget<GuiPanel>();
    bottom_panel->set_background_color({ 0, 0, 0, 64 });
    bottom_panel->set_stretch({ 1.0f, 0.1f });
    init_player_ui(bottom_panel);
    game_menu_layout->add_widget(bottom_panel);

    m_pause_menu->set_associated_widget(m_game_menu);
}

void GameScene::init_pause_menu(const GuiVerticalLayout::SP& main_layout)
{
    m_pause_menu = create_widget<PauseMenu>();
    main_layout->add_widget(m_pause_menu);
}

void GameScene::init_player_ui(const GuiPanel::SP& main_panel)
{
    const GuiHorizontalLayout::SP main_layout = create_layout<GuiHorizontalLayout>();
    main_layout->set_stretch({ 1.0f, 1.0f });
    main_panel->set_layout(main_layout);

    // 1st panel : Undo button
    const GuiAnchorLayout::SP undo_layout = create_layout<GuiAnchorLayout>();
    undo_layout->set_stretch({ 0.1f, 1.0f });
    main_layout->add_layout(undo_layout);

    const GuiButton::SP undo_button = create_widget<GuiButton>();
    undo_button->set_stretch({ 0.9f, 0.75f });
    undo_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    undo_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    undo_button->set_text(ResourceManager::get_font(constants::main_font), "Undo");
    undo_layout->add_widget(undo_button, Horizontal::Center, Vertical::Center);

    // 2nd panel : Player information
    const GuiVerticalLayout::SP player_info_layout = create_layout<GuiVerticalLayout>();
    player_info_layout->set_stretch({ 0.2f, 1.0f });
    main_layout->add_layout(player_info_layout);

    const GuiAnchorLayout::SP name_layout = create_layout<GuiAnchorLayout>();
    name_layout->set_stretch({ 1.0f, 0.5f });
    player_info_layout->add_layout(name_layout);

    const GuiText::SP name_label = create_widget<GuiText>();
    name_label->set_text(ResourceManager::get_font(constants::main_font), "Joueur");
    name_label->set_stretch({ 0.5f, 1.0f });
    name_layout->add_widget(name_label, Horizontal::Center, Vertical::Center);

    const GuiHorizontalLayout::SP money_layout = create_layout<GuiHorizontalLayout>();
    money_layout->set_stretch({ 0.9f, 0.5f });
    money_layout->set_padding_between_items({ 10, 0 });
    player_info_layout->add_layout(money_layout);

    const GuiText::SP total_money_label = create_widget<GuiText>();
    total_money_label->set_text(ResourceManager::get_font(constants::main_font), "Or: 100");
    total_money_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(total_money_label);

    const GuiText::SP money_earned_label = create_widget<GuiText>();
    money_earned_label->set_text(ResourceManager::get_font(constants::main_font), "Or gagne: 2");
    money_earned_label->set_stretch({ 0.45f, 1.0f });
    money_layout->add_widget(money_earned_label);

    // 3rd panel : Unit picking
    const GuiHorizontalLayout::SP unit_layout = create_layout<GuiHorizontalLayout>();
    unit_layout->set_stretch({ 0.6f, 1.0f });
    main_layout->add_layout(unit_layout);

    // 4th panel : End turn button
    const GuiAnchorLayout::SP end_turn_layout = create_layout<GuiAnchorLayout>();
    end_turn_layout->set_stretch({ 0.1f, 1.0f });
    main_layout->add_layout(end_turn_layout);

    const GuiButton::SP end_turn_button = create_widget<GuiButton>();
    end_turn_button->set_stretch({ 0.9f, 0.75f });
    end_turn_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    end_turn_button->set_background_texture_hovered(ResourceManager::get_sprite(sprite_names::ui_blue_button_hovered));
    end_turn_button->set_text(ResourceManager::get_font(constants::main_font), "End");
    end_turn_layout->add_widget(end_turn_button, Horizontal::Center, Vertical::Center);
}