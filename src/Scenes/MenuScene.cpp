#include "Scenes/MenuScene.hpp"

#include "Event.hpp"
#include "Managers/EventManager.hpp"
#include "Managers/SpriteManager.hpp"
#include "Utils/Logs.hpp"
#include "Utils/Utils.hpp"

void MenuScene::init()
{
    m_text = std::make_shared<GuiText>("Bonjour");
    m_text->set_position({ 100, 100 });
}

void MenuScene::update()
{
    m_map.update();
}

void MenuScene::draw()
{
    m_map.draw();
}

void MenuScene::on_mouse_button_down(const Event::MouseButton& event)
{
    logs::message("Mouse pressed: {} {}", event.x, event.y);
}

void MenuScene::on_mouse_button_up(const Event::MouseButton& event)
{
    logs::message("Mouse released: {} {}", event.x, event.y);
}

void MenuScene::on_key_pressed(const Event::KeyboardButton& event)
{
    logs::message("Key pressed: {}", utils::keyboard_key_to_string(event.key));
}

void MenuScene::on_mouse_wheel(const Event::MouseWheel& event)
{
    logs::message("Mouse wheel: {}", event.vertical_delta);
}
