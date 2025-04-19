#include "Konkr/Scenes/MenuScene.hpp"

#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Timer.hpp"
#include "Konkr/Utils/Constants.hpp"

void MenuScene::init()
{
    const GuiPanel::SP center_panel = create_widget<GuiPanel>();
    center_panel->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_grey_panel));
    center_panel->set_pref_size({ 480, 480 });
    center_panel->set_anchor(VerticalAnchor::Center, HorizontalAnchor::Center);
    center_panel->set_align_items(AlignItems::Row);

    const GuiText::SP title = create_widget<GuiText>();
    title->set_text(ResourceManager::get_font(constants::main_font), "Konkr");
    title->set_stretch({ 0.7f, 0.3f });
    title->set_horizontal_anchor(HorizontalAnchor::Center);
    center_panel->add_widget(title);

    const GuiButton::SP play_button = create_widget<GuiButton>();
    play_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    play_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    play_button->set_pref_size({ 240, 80 });
    play_button->set_anchor(VerticalAnchor::Center, HorizontalAnchor::Center);
    play_button->set_text(ResourceManager::get_font(constants::main_font), "Play");
    play_button->set_text_padding({ 20, 10 });
    play_button->set_on_click_callback([] { SceneManager::change_scene(1); });

    const GuiButton::SP exit_button = create_widget<GuiButton>();
    exit_button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_red_button));
    exit_button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_red_button_highlighted));
    exit_button->set_pref_size({ 240, 80 });
    exit_button->set_text_padding({ 20, 10 });
    exit_button->set_anchor(VerticalAnchor::Center, HorizontalAnchor::Center);
    exit_button->set_text(ResourceManager::get_font(constants::main_font), "Exit");
    exit_button->set_on_click_callback([] { quit_game(); });

    const GuiPanel::SP buttons_panel = create_widget<GuiPanel>();
    buttons_panel->set_align_items(AlignItems::Row);
    buttons_panel->set_stretch({ 1.0f, 0.7f });
    buttons_panel->set_horizontal_anchor(HorizontalAnchor::Center);
    buttons_panel->set_items_padding(Vector2f{ 20, 20 });
    buttons_panel->add_widget(play_button);
    buttons_panel->add_widget(exit_button);
    center_panel->add_widget(buttons_panel);

    add_to_ui(center_panel);
}

void MenuScene::update()
{
    Scene::update();
}

void MenuScene::draw()
{
    Scene::draw();
}
