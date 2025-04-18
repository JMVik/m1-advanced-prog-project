#include "Engine/Managers/GuiManager.hpp"

void GuiManager::draw()
{
    m_main_panel.draw();
}

bool GuiManager::handle_on_mouse_move(const Event::MouseMove& event)
{
    return m_main_panel.handle_on_mouse_move(event);
}

bool GuiManager::handle_on_mouse_button_down(const Event::MouseButton& event)
{
    return m_main_panel.handle_on_mouse_button_down(event);
}

bool GuiManager::handle_on_mouse_button_up(const Event::MouseButton& event)
{
    return m_main_panel.handle_on_mouse_button_up(event);
}

void GuiManager::on_window_resize(const Event::WindowResize& event)
{
    m_main_panel.set_size(event.size.cast<float>());
}

void GuiManager::add_to_main_panel(const GuiWidget::SP& widget)
{
    m_main_panel.add_widget(widget);
}
