#include "Konkr/Scenes/MenuScene.hpp"

#include "Engine/Graphics/ShapeDrawer.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/WindowManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Timer.hpp"
#include "Konkr/Utils/Constants.hpp"

void MenuScene::init()
{
    const GuiPanel::SP main_panel = create_widget<GuiPanel>();
    main_panel->set_stretch({ 1.0f, 1.0f });
    main_panel->set_align_items(AlignItems::Row);

    const GuiText::SP title = create_widget<GuiText>();
    title->set_text(ResourceManager::get_font(constants::main_font), "Konkr");
    title->set_stretch({ 0.4f, 0.2f });
    title->set_horizontal_anchor(HorizontalAnchor::Center);
    main_panel->add_widget(title);

    const GuiButton::SP play_button = create_widget<GuiButton>();
    play_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    play_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    play_button->set_pref_size({ 192, 64 });
    play_button->set_horizontal_anchor(HorizontalAnchor::Center);
    play_button->set_text(ResourceManager::get_font(constants::main_font), "Play");
    play_button->set_text_padding({ 40, 10 });
    play_button->set_on_click_callback([] { SceneManager::change_scene(1); });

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

    const GuiPanel::SP buttons_panel = create_widget<GuiPanel>();
    buttons_panel->set_align_items(AlignItems::Row);
    buttons_panel->set_stretch({ 1.0f, 0.8f });
    buttons_panel->set_horizontal_anchor(HorizontalAnchor::Center);
    buttons_panel->set_padding_between_items({ 20, 20 });
    buttons_panel->set_offset_start_items({ 0, -40 });
    buttons_panel->add_widget(play_button);
    buttons_panel->add_widget(editor_button);
    buttons_panel->add_widget(exit_button);
    main_panel->add_widget(buttons_panel);

    add_to_ui(main_panel);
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
