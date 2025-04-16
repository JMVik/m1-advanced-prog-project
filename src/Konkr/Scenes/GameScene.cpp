#include "Konkr/Scenes/GameScene.hpp"

#include "Engine/Event.hpp"
#include "Engine/Managers/EventManager.hpp"
#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Utils.hpp"
#include "Konkr/IO/MapReader.hpp"
#include "Konkr/Utils/Constants.hpp"

void GameScene::init()
{
    m_map = create_scene_object<Map>(map_reader::read_map(constants::path_hex_map4));
    m_game_manager = create_scene_object<GameManager>(m_map);
    m_game_ui = create_scene_object<GameInteractionManager>(m_map, m_game_manager);
}

void GameScene::update()
{
    Scene::update();
}

void GameScene::draw()
{
    Scene::draw();
}

void GameScene::on_mouse_button_down(const Event::MouseButton& event)
{
    Scene::on_mouse_button_down(event);
    logs::message("Mouse pressed: {} {}", event.position.x, event.position.y);
}

void GameScene::on_mouse_button_up(const Event::MouseButton& event)
{
    Scene::on_mouse_button_up(event);
    logs::message("Mouse released: {} {}", event.position.x, event.position.y);
}

void GameScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    logs::message("Key pressed: {}", engine_utils::keyboard_key_to_string(event.key));
    if (event.key == Keyboard::Key::G)
        SceneManager::change_scene(0);
}

void GameScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    Scene::on_mouse_wheel(event);
    logs::message("Mouse wheel: {}", event.vertical_delta);
}
