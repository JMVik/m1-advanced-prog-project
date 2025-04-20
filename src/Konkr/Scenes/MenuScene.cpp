#include "Konkr/Scenes/MenuScene.hpp"

#include "Engine/Graphics/ShapeDrawer.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Timer.hpp"
#include "Konkr/Utils/Constants.hpp"

void MenuScene::init()
{
    m_main_panel = create_widget<GuiPanel>();
    m_main_panel->set_stretch({ 1.0f, 1.0f });
    m_main_panel->set_align_items(AlignItems::Row);
    add_to_ui(m_main_panel);

    const GuiText::SP title = create_widget<GuiText>();
    title->set_text(ResourceManager::get_font(constants::main_font), "Konkr");
    title->set_stretch({ 0.35f, 0.2f });
    title->set_horizontal_anchor(HorizontalAnchor::Center);
    m_main_panel->add_widget(title);

    init_main_menu();
    init_play_menu();
}

void MenuScene::update()
{
    Scene::update();
}

void MenuScene::draw()
{
    shape_drawer::draw_recti(m_background_rect, s_background_color);
    Scene::draw();
}

void MenuScene::on_window_resize(const Event::WindowResize& event)
{
    Scene::on_window_resize(event);
    m_background_rect.w = event.size.x;
    m_background_rect.h = event.size.y;
}

void MenuScene::init_main_menu()
{
    const GuiButton::SP play_button = create_widget<GuiButton>();
    play_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    play_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    play_button->set_pref_size({ 192, 64 });
    play_button->set_horizontal_anchor(HorizontalAnchor::Center);
    play_button->set_text(ResourceManager::get_font(constants::main_font), "Play");
    play_button->set_text_padding({ 40, 10 });
    play_button->set_on_click_callback([this] { m_main_menu->set_visible(false); m_play_menu->set_visible(true); });

    const GuiButton::SP editor_button = create_widget<GuiButton>();
    editor_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    editor_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    editor_button->set_pref_size({ 192, 64 });
    editor_button->set_text_padding({ 40, 10 });
    editor_button->set_horizontal_anchor(HorizontalAnchor::Center);
    editor_button->set_text(ResourceManager::get_font(constants::main_font), "Editor");
    editor_button->set_on_click_callback([] { SceneManager::change_scene(2); });

    const GuiButton::SP exit_button = create_widget<GuiButton>();
    exit_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_red_button));
    exit_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_red_button_highlighted));
    exit_button->set_pref_size({ 192, 64 });
    exit_button->set_text_padding({ 40, 10 });
    exit_button->set_horizontal_anchor(HorizontalAnchor::Center);
    exit_button->set_text(ResourceManager::get_font(constants::main_font), "Exit");
    exit_button->set_on_click_callback([] { quit_game(); });

    m_main_menu = create_widget<GuiPanel>();
    m_main_menu->set_align_items(AlignItems::Row);
    m_main_menu->set_stretch({ 1.0f, 0.8f });
    m_main_menu->set_padding_between_items({ 20, 20 });
    m_main_menu->set_offset_start_items({ 0, -20 });
    m_main_menu->add_widget(play_button);
    m_main_menu->add_widget(editor_button);
    m_main_menu->add_widget(exit_button);
    m_main_panel->add_widget(m_main_menu);
}

void MenuScene::init_play_menu()
{
    m_play_menu = create_widget<GuiPanel>();
    m_play_menu->set_align_items(AlignItems::Row);
    m_play_menu->set_stretch({ 1.0f, 0.8f });
    m_play_menu->set_horizontal_anchor(HorizontalAnchor::Center);
    m_play_menu->set_visible(false);
    
    const GuiText::SP select_map_text = create_widget<GuiText>();
    select_map_text->set_text(ResourceManager::get_font(constants::main_font), "Select a map");
    select_map_text->set_stretch({ 0.3f, 0.15f });
    select_map_text->set_horizontal_anchor(HorizontalAnchor::Center);
    m_play_menu->add_widget(select_map_text);

    const GuiPanel::SP map_selection_panel = create_widget<GuiPanel>();
    map_selection_panel->set_stretch({ 1.0f, 0.7f });
    map_selection_panel->set_horizontal_anchor(HorizontalAnchor::Center);
    map_selection_panel->set_align_items(AlignItems::Column);
    map_selection_panel->set_padding_between_items({ 20, 20 });
    m_play_menu->add_widget(map_selection_panel);

    const GuiButton::SP map1_button = create_widget<GuiButton>();
    map1_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    map1_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    map1_button->set_pref_size({ 192, 64 });
    map1_button->set_text(ResourceManager::get_font(constants::main_font), "Map 1");
    map1_button->set_text_padding({ 40, 10 });
    map1_button->set_vertical_anchor(VerticalAnchor::Center);
    map1_button->set_on_click_callback([]
    {
        SceneManager::set_scene_data(constants::menu_map_selected, constants::path_hex_map1);
        SceneManager::change_scene(1);
    });
    map_selection_panel->add_widget(map1_button);

    const GuiButton::SP map4_button = create_widget<GuiButton>();
    map4_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    map4_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    map4_button->set_pref_size({ 192, 64 });
    map4_button->set_text(ResourceManager::get_font(constants::main_font), "Map 4");
    map4_button->set_text_padding({ 40, 10 });
    map4_button->set_vertical_anchor(VerticalAnchor::Center);
    map4_button->set_on_click_callback([]
    {
        SceneManager::set_scene_data(constants::menu_map_selected, constants::path_hex_map4);
        SceneManager::change_scene(1);
    });
    map_selection_panel->add_widget(map4_button);

    const GuiButton::SP back_button = create_widget<GuiButton>();
    back_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    back_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    back_button->set_pref_size({ 192, 64 });
    back_button->set_text(ResourceManager::get_font(constants::main_font), "Back");
    back_button->set_horizontal_anchor(HorizontalAnchor::Center);
    back_button->set_text_padding({ 40, 10 });
    back_button->set_on_click_callback([this] { m_main_menu->set_visible(true); m_play_menu->set_visible(false); });
    m_play_menu->add_widget(back_button);

    m_main_panel->add_widget(m_play_menu);
}
