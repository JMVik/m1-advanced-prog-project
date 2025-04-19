#include "Engine/Managers/GuiManager.hpp"

bool GuiManager::debug_mode = false;

void GuiManager::draw()
{
    if (debug_mode)
        m_main_panel.draw_debug();
    else
        m_main_panel.draw();
}

bool GuiManager::is_on_interactable_ui_element(const Vector2f& point) const
{
    return m_main_panel.is_on_interactable_element(point);
}

void GuiManager::on_mouse_move(const Event::MouseMove& event)
{
    m_main_panel.on_mouse_move(event);
}

void GuiManager::on_mouse_button_down(const Event::MouseButton& event)
{
    m_main_panel.on_mouse_button_down(event);
}

void GuiManager::on_mouse_button_up(const Event::MouseButton& event)
{
    m_main_panel.on_mouse_button_up(event);
}

void GuiManager::on_window_resize(const Event::WindowResize& event)
{
    m_main_panel.set_size(event.size.cast<float>());
}

void GuiManager::add_to_main_panel(const GuiWidget::SP& widget)
{
    m_main_panel.add_widget(widget);
}