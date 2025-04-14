#include "Konkr/Scenes/MenuScene.hpp"

#include "Engine/Managers/SceneManager.hpp"
#include "Engine/Utils/Logs.hpp"
#include "Engine/Utils/Utils.hpp"

void MenuScene::init()
{

}

void MenuScene::update()
{
    Scene::update();
}

void MenuScene::draw()
{
    Scene::draw();
}

void MenuScene::on_mouse_button_down(const Event::MouseButton& event)
{
    Scene::on_mouse_button_down(event);
    logs::message("Mouse pressed: {} {}", event.position.x, event.position.y);
}

void MenuScene::on_mouse_button_up(const Event::MouseButton& event)
{
    Scene::on_mouse_button_up(event);
    logs::message("Mouse released: {} {}", event.position.x, event.position.y);
}

void MenuScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    logs::message("Key pressed: {}", engine_utils::keyboard_key_to_string(event.key));
    if (event.key == Keyboard::Key::G)
    {
        SceneManager::change_scene(1);
    }
}

void MenuScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    Scene::on_mouse_wheel(event);
    logs::message("Mouse wheel: {}", event.vertical_delta);
}
