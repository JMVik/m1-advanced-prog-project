#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Utils.hpp"

void MenuScene::init()
{
    m_text = std::make_shared<GuiText>("Bonjour");
    m_text->set_position({ 100, 100 });
    m_map = std::make_shared<Map>(64);
    add_scene_object(m_map);
}

void MenuScene::update()
{
    Scene::update();
}

void MenuScene::draw()
{
    Scene::draw();
    m_text->draw();
}

void MenuScene::on_mouse_button_down(const Event::MouseButton& event)
{
    Scene::on_mouse_button_down(event);
    logs::message("Mouse pressed: {} {}", event.x, event.y);
}

void MenuScene::on_mouse_button_up(const Event::MouseButton& event)
{
    Scene::on_mouse_button_up(event);
    logs::message("Mouse released: {} {}", event.x, event.y);
}

void MenuScene::on_key_pressed(const Event::KeyboardButton& event)
{
    Scene::on_key_pressed(event);
    logs::message("Key pressed: {}", utils::keyboard_key_to_string(event.key));
}

void MenuScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    Scene::on_mouse_wheel(event);
    logs::message("Mouse wheel: {}", event.vertical_delta);
}
