#include "Konkr/Scenes/MenuScene.hpp"

#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Timer.hpp"
#include "Engine/Utils/Utils.hpp"
#include "Konkr/Utils/Constants.hpp"

void MenuScene::init()
{
    const GuiPanel::SP panel = create_widget<GuiPanel>();
    panel->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_grey_panel));
    panel->set_pref_size({ 640, 360 });
    panel->set_align(VerticalAlign::Center, HorizontalAlign::Center);
    panel->set_name("PanelMenuScene");

    const GuiButton::SP button = create_widget<GuiButton>();
    button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    button->set_align(VerticalAlign::Center, HorizontalAlign::Center);
    button->set_pref_size({ 288, 96 });
    button->set_text(ResourceManager::get_font(constants::main_font), "Start Game");
    button->set_text_padding({ 20, 20 });
    button->set_on_click_callback([] { SceneManager::change_scene(1); });
    button->set_name("ButtonStartGame");
    panel->add_widget(button);

    add_to_ui(panel);
}

void MenuScene::update()
{
    Scene::update();
}

void MenuScene::draw()
{
    Scene::draw();
}
