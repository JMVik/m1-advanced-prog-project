#include "Scenes/GameScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Utils.hpp"
#include "IO/MapReader.hpp"
#include "Utils/Constants.hpp"

void GameScene::init()
{
    m_text = std::make_shared<GuiText>("Bonjour");
    m_text->set_position({ 100, 100 });
    m_map = std::make_shared<Map>(map_reader::read_map(HEX_MAP1_PATH));
    add_scene_object(m_map);
    m_game_manager = std::make_shared<GameManager>();
    m_game_manager->set_map(m_map);
    add_scene_object(m_game_manager);
}

void GameScene::update()
{
    Scene::update();
}

void GameScene::draw()
{
    Scene::draw();
    m_text->draw();
}

void GameScene::on_mouse_button_down(const Event::MouseButton& event)
{
    Scene::on_mouse_button_down(event);
    logs::message("Mouse pressed: {} {}", event.x, event.y);
}

void GameScene::on_mouse_button_up(const Event::MouseButton& event)
{
    Scene::on_mouse_button_up(event);
    logs::message("Mouse released: {} {}", event.x, event.y);
}

void GameScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    logs::message("Key pressed: {}", utils::keyboard_key_to_string(event.key));
    if (event.key == Keyboard::Key::G)
    {
        SceneManager::change_scene(0);
    }
}

void GameScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    Scene::on_mouse_wheel(event);
    logs::message("Mouse wheel: {}", event.vertical_delta);
}
