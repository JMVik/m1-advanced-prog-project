#include "Konkr/Scenes/GameScene.hpp"

#include "Engine/Managers/EventManager.hpp"
#include "Engine/Managers/ResourceManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Managers/WindowManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Konkr/IO/MapReader.hpp"
#include "Konkr/Utils/Constants.hpp"

void GameScene::init()
{
    m_map = create_scene_object<Map>();
    m_game_manager = create_scene_object<GameManager>(m_map);
    m_game_ui = create_scene_object<GameInteractionManager>(m_map, m_game_manager);

    const GuiPanel::SP panel = create_widget<GuiPanel>();
    panel->set_anchor(VerticalAnchor::Bottom, HorizontalAnchor::Center);
    panel->set_pref_size({ WindowManager::get_size().x, 100 });

    const GuiButton::SP button = create_widget<GuiButton>();
    button->set_background_texture(ResourceManager::get_sprite(sprite_names::ui_blue_button));
    button->set_background_texture_highlighted(ResourceManager::get_sprite(sprite_names::ui_blue_button_highlighted));
    button->set_anchor(VerticalAnchor::Bottom, HorizontalAnchor::Center);
    button->set_pref_size({ 144, 48 });
    button->set_text_padding({ 20, 10 });
    button->set_text(ResourceManager::get_font(constants::main_font), "Back to Menu");
    button->set_on_click_callback([] { SceneManager::change_scene(0); });
    panel->add_widget(button);

    add_to_ui(panel);
}

void GameScene::on_enter()
{
    m_map->set_map(map_reader::read_map(SceneManager::get_scene_data<std::string>(constants::menu_map_selected)));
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
